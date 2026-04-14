#include <mysql/mysql.h>
#include "httplib.h"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

string jsonEscape(const string& s) {
    string out;
    for (char c : s) {
        switch (c) {
            case '\"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default: out += c;
        }
    }
    return out;
}

bool isDigits(const string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

string escapeSql(MYSQL* conn, const string& input) {
    string out;
    out.resize(input.size() * 2 + 1);
    unsigned long len = mysql_real_escape_string(conn, &out[0], input.c_str(), input.size());
    out.resize(len);
    return out;
}

void addCors(httplib::Response& res) {
    res.set_header("Access-Control-Allow-Origin", "*");
    res.set_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
    res.set_header("Access-Control-Allow-Headers", "Content-Type");
}

bool runSelectJson(MYSQL* conn, const string& query, string& jsonOut, string& errorOut) {
    if (mysql_query(conn, query.c_str())) {
        errorOut = mysql_error(conn);
        return false;
    }

    MYSQL_RES* result = mysql_store_result(conn);
    if (!result) {
        errorOut = mysql_error(conn);
        return false;
    }

    MYSQL_FIELD* fields = mysql_fetch_fields(result);
    int numFields = mysql_num_fields(result);

    ostringstream json;
    json << "[";

    MYSQL_ROW row;
    bool firstRow = true;

    while ((row = mysql_fetch_row(result))) {
        if (!firstRow) json << ",";
        firstRow = false;

        json << "{";
        for (int i = 0; i < numFields; i++) {
            if (i > 0) json << ",";
            string key = fields[i].name;
            string value = row[i] ? row[i] : "";
            json << "\"" << jsonEscape(key) << "\":\"" << jsonEscape(value) << "\"";
        }
        json << "}";
    }

    json << "]";
    jsonOut = json.str();

    mysql_free_result(result);
    return true;
}

bool runExec(MYSQL* conn, const string& query, string& errorOut) {
    if (mysql_query(conn, query.c_str())) {
        errorOut = mysql_error(conn);
        return false;
    }
    return true;
}

int main() {
    MYSQL* conn = mysql_init(nullptr);
    if (!conn) {
        cerr << "mysql_init failed.\n";
        return 1;
    }

    if (!mysql_real_connect(conn, "localhost", "libraryapp", "LibraryPass123!", "LibraryManagementDB", 3306, nullptr, 0)) {
        cerr << "MySQL connection failed: " << mysql_error(conn) << endl;
        mysql_close(conn);
        return 1;
    }

    cout << "Connected to MySQL.\n";

    httplib::Server svr;

    svr.Options(R"(.*)", [](const httplib::Request&, httplib::Response& res) {
        addCors(res);
        res.status = 204;
    });

    svr.Get("/api/health", [](const httplib::Request&, httplib::Response& res) {
        addCors(res);
        res.set_content("{\"success\":true,\"message\":\"API is running\"}", "application/json");
    });

    svr.Get("/api/login", [&](const httplib::Request& req, httplib::Response& res) {
        addCors(res);

        if (!req.has_param("username") || !req.has_param("password")) {
            res.set_content("{\"success\":false,\"message\":\"Missing username or password\"}", "application/json");
            return;
        }

        string username = escapeSql(conn, req.get_param_value("username"));
        string password = escapeSql(conn, req.get_param_value("password"));

        string query =
            "SELECT user_id, role_id, full_name "
            "FROM users "
            "WHERE username = '" + username + "' "
            "AND password = '" + password + "' "
            "AND account_status = 'active' "
            "LIMIT 1";

        if (mysql_query(conn, query.c_str())) {
            string msg = "{\"success\":false,\"message\":\"" + jsonEscape(mysql_error(conn)) + "\"}";
            res.set_content(msg, "application/json");
            return;
        }

        MYSQL_RES* result = mysql_store_result(conn);
        if (!result) {
            string msg = "{\"success\":false,\"message\":\"" + jsonEscape(mysql_error(conn)) + "\"}";
            res.set_content(msg, "application/json");
            return;
        }

        MYSQL_ROW row = mysql_fetch_row(result);
        if (!row) {
            mysql_free_result(result);
            res.set_content("{\"success\":false,\"message\":\"Invalid login\"}", "application/json");
            return;
        }

        string userId = row[0] ? row[0] : "";
        string roleId = row[1] ? row[1] : "";
        string fullName = row[2] ? row[2] : "";

        mysql_free_result(result);

        string json =
            "{\"success\":true,"
            "\"user_id\":\"" + jsonEscape(userId) + "\","
            "\"role_id\":\"" + jsonEscape(roleId) + "\","
            "\"full_name\":\"" + jsonEscape(fullName) + "\"}";

        res.set_content(json, "application/json");
    });

    svr.Get("/api/search", [&](const httplib::Request& req, httplib::Response& res) {
        addCors(res);

        if (!req.has_param("type") || !req.has_param("q")) {
            res.set_content("{\"success\":false,\"message\":\"Missing type or q\"}", "application/json");
            return;
        }

        string type = req.get_param_value("type");
        string q = escapeSql(conn, req.get_param_value("q"));

        string field = "b.title";
        if (type == "author") field = "a.author_name";
        else if (type == "genre") field = "c.category_name";
        else if (type == "isbn") field = "b.isbn";

        string query =
            "SELECT b.book_id, b.title, a.author_name, c.category_name, b.isbn "
            "FROM books b "
            "JOIN authors a ON b.author_id = a.author_id "
            "LEFT JOIN categories c ON b.category_id = c.category_id "
            "WHERE " + field + " LIKE '%" + q + "%'";

        string rowsJson, error;
        if (!runSelectJson(conn, query, rowsJson, error)) {
            string msg = "{\"success\":false,\"message\":\"" + jsonEscape(error) + "\"}";
            res.set_content(msg, "application/json");
            return;
        }

        string json = "{\"success\":true,\"results\":" + rowsJson + "}";
        res.set_content(json, "application/json");
    });

    svr.Get("/api/available", [&](const httplib::Request&, httplib::Response& res) {
        addCors(res);

        string query =
            "SELECT bc.copy_id, b.title, a.author_name, bc.shelf_location, bc.availability_status "
            "FROM book_copies bc "
            "JOIN books b ON bc.book_id = b.book_id "
            "JOIN authors a ON b.author_id = a.author_id "
            "WHERE bc.availability_status = 'available'";

        string rowsJson, error;
        if (!runSelectJson(conn, query, rowsJson, error)) {
            string msg = "{\"success\":false,\"message\":\"" + jsonEscape(error) + "\"}";
            res.set_content(msg, "application/json");
            return;
        }

        string json = "{\"success\":true,\"results\":" + rowsJson + "}";
        res.set_content(json, "application/json");
    });

    svr.Get("/api/borrow", [&](const httplib::Request& req, httplib::Response& res) {
        addCors(res);

        if (!req.has_param("user_id") || !req.has_param("copy_id")) {
            res.set_content("{\"success\":false,\"message\":\"Missing user_id or copy_id\"}", "application/json");
            return;
        }

        string userId = req.get_param_value("user_id");
        string copyId = req.get_param_value("copy_id");

        if (!isDigits(userId) || !isDigits(copyId)) {
            res.set_content("{\"success\":false,\"message\":\"Invalid numeric values\"}", "application/json");
            return;
        }

        string checkQuery =
            "SELECT availability_status FROM book_copies WHERE copy_id = " + copyId;

        if (mysql_query(conn, checkQuery.c_str())) {
            string msg = "{\"success\":false,\"message\":\"" + jsonEscape(mysql_error(conn)) + "\"}";
            res.set_content(msg, "application/json");
            return;
        }

        MYSQL_RES* result = mysql_store_result(conn);
        if (!result) {
            string msg = "{\"success\":false,\"message\":\"" + jsonEscape(mysql_error(conn)) + "\"}";
            res.set_content(msg, "application/json");
            return;
        }

        MYSQL_ROW row = mysql_fetch_row(result);
        if (!row) {
            mysql_free_result(result);
            res.set_content("{\"success\":false,\"message\":\"Copy not found\"}", "application/json");
            return;
        }

        string status = row[0] ? row[0] : "";
        mysql_free_result(result);

        if (status != "available") {
            res.set_content("{\"success\":false,\"message\":\"Copy is not available\"}", "application/json");
            return;
        }

        string error;
        string insertLoan =
            "INSERT INTO loans (user_id, copy_id, issue_date, due_date, handled_by_librarian_id) "
            "VALUES (" + userId + ", " + copyId + ", CURDATE(), DATE_ADD(CURDATE(), INTERVAL 14 DAY), 2)";

        if (!runExec(conn, insertLoan, error)) {
            string msg = "{\"success\":false,\"message\":\"" + jsonEscape(error) + "\"}";
            res.set_content(msg, "application/json");
            return;
        }

        string updateCopy =
            "UPDATE book_copies SET availability_status = 'borrowed' WHERE copy_id = " + copyId;

        if (!runExec(conn, updateCopy, error)) {
            string msg = "{\"success\":false,\"message\":\"" + jsonEscape(error) + "\"}";
            res.set_content(msg, "application/json");
            return;
        }

        res.set_content("{\"success\":true,\"message\":\"Book borrowed successfully\"}", "application/json");
    });

    svr.Get("/api/myloans", [&](const httplib::Request& req, httplib::Response& res) {
        addCors(res);

        if (!req.has_param("user_id")) {
            res.set_content("{\"success\":false,\"message\":\"Missing user_id\"}", "application/json");
            return;
        }

        string userId = req.get_param_value("user_id");
        if (!isDigits(userId)) {
            res.set_content("{\"success\":false,\"message\":\"Invalid user_id\"}", "application/json");
            return;
        }

        string query =
            "SELECT l.loan_id, b.title, l.issue_date, l.due_date, "
            "IFNULL(l.return_date, '') AS return_date "
            "FROM loans l "
            "JOIN book_copies bc ON l.copy_id = bc.copy_id "
            "JOIN books b ON bc.book_id = b.book_id "
            "WHERE l.user_id = " + userId + " "
            "ORDER BY l.loan_id DESC";

        string rowsJson, error;
        if (!runSelectJson(conn, query, rowsJson, error)) {
            string msg = "{\"success\":false,\"message\":\"" + jsonEscape(error) + "\"}";
            res.set_content(msg, "application/json");
            return;
        }

        string json = "{\"success\":true,\"results\":" + rowsJson + "}";
        res.set_content(json, "application/json");
    });

    svr.Get("/api/return", [&](const httplib::Request& req, httplib::Response& res) {
        addCors(res);

        if (!req.has_param("loan_id")) {
            res.set_content("{\"success\":false,\"message\":\"Missing loan_id\"}", "application/json");
            return;
        }

        string loanId = req.get_param_value("loan_id");
        if (!isDigits(loanId)) {
            res.set_content("{\"success\":false,\"message\":\"Invalid loan_id\"}", "application/json");
            return;
        }

        string checkQuery =
            "SELECT copy_id, IFNULL(return_date, '') FROM loans WHERE loan_id = " + loanId;

        if (mysql_query(conn, checkQuery.c_str())) {
            string msg = "{\"success\":false,\"message\":\"" + jsonEscape(mysql_error(conn)) + "\"}";
            res.set_content(msg, "application/json");
            return;
        }

        MYSQL_RES* result = mysql_store_result(conn);
        if (!result) {
            string msg = "{\"success\":false,\"message\":\"" + jsonEscape(mysql_error(conn)) + "\"}";
            res.set_content(msg, "application/json");
            return;
        }

        MYSQL_ROW row = mysql_fetch_row(result);
        if (!row) {
            mysql_free_result(result);
            res.set_content("{\"success\":false,\"message\":\"Loan not found\"}", "application/json");
            return;
        }

        string copyId = row[0] ? row[0] : "";
        string returnDate = row[1] ? row[1] : "";

        mysql_free_result(result);

        if (!returnDate.empty()) {
            res.set_content("{\"success\":false,\"message\":\"Loan already returned\"}", "application/json");
            return;
        }

        string error;
        string updateLoan =
            "UPDATE loans SET return_date = CURDATE() WHERE loan_id = " + loanId;

        if (!runExec(conn, updateLoan, error)) {
            string msg = "{\"success\":false,\"message\":\"" + jsonEscape(error) + "\"}";
            res.set_content(msg, "application/json");
            return;
        }

        string updateCopy =
            "UPDATE book_copies SET availability_status = 'available' WHERE copy_id = " + copyId;

        if (!runExec(conn, updateCopy, error)) {
            string msg = "{\"success\":false,\"message\":\"" + jsonEscape(error) + "\"}";
            res.set_content(msg, "application/json");
            return;
        }

        res.set_content("{\"success\":true,\"message\":\"Book returned successfully\"}", "application/json");
    });

    svr.Get("/api/addbook", [&](const httplib::Request& req, httplib::Response& res) {
        addCors(res);

        vector<string> needed = {"title", "author", "publisher", "isbn", "genre", "year", "shelf"};
        for (const auto& key : needed) {
            if (!req.has_param(key)) {
                string msg = "{\"success\":false,\"message\":\"Missing parameter: " + key + "\"}";
                res.set_content(msg, "application/json");
                return;
            }
        }

        string title = escapeSql(conn, req.get_param_value("title"));
        string author = escapeSql(conn, req.get_param_value("author"));
        string publisher = escapeSql(conn, req.get_param_value("publisher"));
        string isbn = escapeSql(conn, req.get_param_value("isbn"));
        string genre = escapeSql(conn, req.get_param_value("genre"));
        string year = req.get_param_value("year");
        string shelf = escapeSql(conn, req.get_param_value("shelf"));

        if (!isDigits(year)) {
            res.set_content("{\"success\":false,\"message\":\"Year must be numeric\"}", "application/json");
            return;
        }

        string error;

        string authorQuery = "SELECT author_id FROM authors WHERE author_name = '" + author + "' LIMIT 1";
        string authorId;

        if (mysql_query(conn, authorQuery.c_str()) == 0) {
            MYSQL_RES* result = mysql_store_result(conn);
            if (result) {
                MYSQL_ROW row = mysql_fetch_row(result);
                if (row) authorId = row[0];
                mysql_free_result(result);
            }
        }

        if (authorId.empty()) {
            string insertAuthor = "INSERT INTO authors (author_name) VALUES ('" + author + "')";
            if (!runExec(conn, insertAuthor, error)) {
                string msg = "{\"success\":false,\"message\":\"" + jsonEscape(error) + "\"}";
                res.set_content(msg, "application/json");
                return;
            }
            authorId = to_string(mysql_insert_id(conn));
        }

        string categoryQuery = "SELECT category_id FROM categories WHERE category_name = '" + genre + "' LIMIT 1";
        string categoryId;

        if (mysql_query(conn, categoryQuery.c_str()) == 0) {
            MYSQL_RES* result = mysql_store_result(conn);
            if (result) {
                MYSQL_ROW row = mysql_fetch_row(result);
                if (row) categoryId = row[0];
                mysql_free_result(result);
            }
        }

        if (categoryId.empty()) {
            string insertCategory = "INSERT INTO categories (category_name) VALUES ('" + genre + "')";
            if (!runExec(conn, insertCategory, error)) {
                string msg = "{\"success\":false,\"message\":\"" + jsonEscape(error) + "\"}";
                res.set_content(msg, "application/json");
                return;
            }
            categoryId = to_string(mysql_insert_id(conn));
        }

        string insertBook =
            "INSERT INTO books (title, author_id, publisher, isbn, category_id, publish_year) VALUES ('" +
            title + "', " + authorId + ", '" + publisher + "', '" + isbn + "', " + categoryId + ", " + year + ")";

        if (!runExec(conn, insertBook, error)) {
            string msg = "{\"success\":false,\"message\":\"" + jsonEscape(error) + "\"}";
            res.set_content(msg, "application/json");
            return;
        }

        string bookId = to_string(mysql_insert_id(conn));

        string insertCopy =
            "INSERT INTO book_copies (book_id, shelf_location, availability_status) VALUES (" +
            bookId + ", '" + shelf + "', 'available')";

        if (!runExec(conn, insertCopy, error)) {
            string msg = "{\"success\":false,\"message\":\"" + jsonEscape(error) + "\"}";
            res.set_content(msg, "application/json");
            return;
        }

        res.set_content("{\"success\":true,\"message\":\"Book added successfully\"}", "application/json");
    });

    cout << "Server running at http://localhost:8080\n";
    svr.listen("0.0.0.0", 8080);

    mysql_close(conn);
    return 0;
}
