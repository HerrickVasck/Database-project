#include "BookManager.h"
#include <iostream>
#include <limits>

using namespace std;

BookManager::BookManager(DatabaseManager& databaseManager) : db(databaseManager) {}

static void printQueryResults(MYSQL* conn, const string& query) {
    if (mysql_query(conn, query.c_str())) {
        cerr << "Query failed: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_RES* result = mysql_store_result(conn);
    if (result == nullptr) {
        cerr << "Failed to store result: " << mysql_error(conn) << endl;
        return;
    }

    int numFields = mysql_num_fields(result);
    MYSQL_FIELD* fields = mysql_fetch_fields(result);

    cout << "\n--------------------------------------------------\n";
    for (int i = 0; i < numFields; i++) {
        cout << fields[i].name << "\t";
    }
    cout << "\n--------------------------------------------------\n";

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(result))) {
        for (int i = 0; i < numFields; i++) {
            cout << (row[i] ? row[i] : "NULL") << "\t";
        }
        cout << endl;
    }

    cout << "--------------------------------------------------\n";
    mysql_free_result(result);
}

void BookManager::searchByTitle() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string title;
    cout << "Enter title keyword: ";
    getline(cin, title);

    string query =
        "SELECT b.book_id, b.title, a.author_name, c.category_name, b.isbn "
        "FROM books b "
        "JOIN authors a ON b.author_id = a.author_id "
        "LEFT JOIN categories c ON b.category_id = c.category_id "
        "WHERE b.title LIKE '%" + title + "%'";

    printQueryResults(db.getConnection(), query);
}

void BookManager::searchByAuthor() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string author;
    cout << "Enter author keyword: ";
    getline(cin, author);

    string query =
        "SELECT b.book_id, b.title, a.author_name, c.category_name, b.isbn "
        "FROM books b "
        "JOIN authors a ON b.author_id = a.author_id "
        "LEFT JOIN categories c ON b.category_id = c.category_id "
        "WHERE a.author_name LIKE '%" + author + "%'";

    printQueryResults(db.getConnection(), query);
}

void BookManager::searchByGenre() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string genre;
    cout << "Enter genre keyword: ";
    getline(cin, genre);

    string query =
        "SELECT b.book_id, b.title, a.author_name, c.category_name, b.isbn "
        "FROM books b "
        "JOIN authors a ON b.author_id = a.author_id "
        "LEFT JOIN categories c ON b.category_id = c.category_id "
        "WHERE c.category_name LIKE '%" + genre + "%'";

    printQueryResults(db.getConnection(), query);
}

void BookManager::searchByISBN() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string isbn;
    cout << "Enter exact ISBN: ";
    getline(cin, isbn);

    string query =
        "SELECT b.book_id, b.title, a.author_name, c.category_name, b.isbn "
        "FROM books b "
        "JOIN authors a ON b.author_id = a.author_id "
        "LEFT JOIN categories c ON b.category_id = c.category_id "
        "WHERE b.isbn = '" + isbn + "'";

    printQueryResults(db.getConnection(), query);
}

void BookManager::showAvailableCopies() {
    string query =
        "SELECT bc.copy_id, b.title, a.author_name, bc.shelf_location, bc.availability_status "
        "FROM book_copies bc "
        "JOIN books b ON bc.book_id = b.book_id "
        "JOIN authors a ON b.author_id = a.author_id "
        "WHERE bc.availability_status = 'available'";

    printQueryResults(db.getConnection(), query);
}
