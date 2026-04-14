#include "LoanManager.h"
#include <iostream>
#include <string>

using namespace std;

LoanManager::LoanManager(DatabaseManager& databaseManager) : db(databaseManager) {}

void LoanManager::borrowBook(int userId, int librarianId) {
    int copyId;

    cout << "Enter copy ID to borrow: ";
    cin >> copyId;

    string checkQuery =
        "SELECT availability_status FROM book_copies WHERE copy_id = " + to_string(copyId);

    if (mysql_query(db.getConnection(), checkQuery.c_str())) {
        cerr << "Check query failed: " << mysql_error(db.getConnection()) << endl;
        return;
    }

    MYSQL_RES* result = mysql_store_result(db.getConnection());
    if (result == nullptr) {
        cerr << "Failed to store result." << endl;
        return;
    }

    MYSQL_ROW row = mysql_fetch_row(result);

    if (row == nullptr) {
        cout << "Copy ID not found." << endl;
        mysql_free_result(result);
        return;
    }

    string status = row[0] ? row[0] : "";
    mysql_free_result(result);

    if (status != "available") {
        cout << "That copy is not available." << endl;
        return;
    }

    string insertLoan =
        "INSERT INTO loans (user_id, copy_id, issue_date, due_date, handled_by_librarian_id) "
        "VALUES (" + to_string(userId) + ", " + to_string(copyId) + ", CURDATE(), DATE_ADD(CURDATE(), INTERVAL 14 DAY), " + to_string(librarianId) + ")";

    if (mysql_query(db.getConnection(), insertLoan.c_str())) {
        cerr << "Insert loan failed: " << mysql_error(db.getConnection()) << endl;
        return;
    }

    string updateCopy =
        "UPDATE book_copies SET availability_status = 'borrowed' WHERE copy_id = " + to_string(copyId);

    if (mysql_query(db.getConnection(), updateCopy.c_str())) {
        cerr << "Update copy failed: " << mysql_error(db.getConnection()) << endl;
        return;
    }

    cout << "Book borrowed successfully." << endl;
}

void LoanManager::returnBook() {
    int loanId;

    cout << "Enter loan ID to return: ";
    cin >> loanId;

    string checkQuery =
        "SELECT copy_id, return_date FROM loans WHERE loan_id = " + to_string(loanId);

    if (mysql_query(db.getConnection(), checkQuery.c_str())) {
        cerr << "Check loan query failed: " << mysql_error(db.getConnection()) << endl;
        return;
    }

    MYSQL_RES* result = mysql_store_result(db.getConnection());
    if (result == nullptr) {
        cerr << "Failed to store loan result." << endl;
        return;
    }

    MYSQL_ROW row = mysql_fetch_row(result);

    if (row == nullptr) {
        cout << "Loan ID not found." << endl;
        mysql_free_result(result);
        return;
    }

    int copyId = stoi(row[0]);
    string returnDate = row[1] ? row[1] : "";

    mysql_free_result(result);

    if (!returnDate.empty()) {
        cout << "This loan has already been returned." << endl;
        return;
    }

    string updateLoan =
        "UPDATE loans SET return_date = CURDATE() WHERE loan_id = " + to_string(loanId);

    if (mysql_query(db.getConnection(), updateLoan.c_str())) {
        cerr << "Update loan failed: " << mysql_error(db.getConnection()) << endl;
        return;
    }

    string updateCopy =
        "UPDATE book_copies SET availability_status = 'available' WHERE copy_id = " + to_string(copyId);

    if (mysql_query(db.getConnection(), updateCopy.c_str())) {
        cerr << "Update copy failed: " << mysql_error(db.getConnection()) << endl;
        return;
    }

    cout << "Book returned successfully." << endl;
}

void LoanManager::showUserLoans(int userId) {
    string query =
        "SELECT l.loan_id, b.title, l.issue_date, l.due_date, l.return_date "
        "FROM loans l "
        "JOIN book_copies bc ON l.copy_id = bc.copy_id "
        "JOIN books b ON bc.book_id = b.book_id "
        "WHERE l.user_id = " + to_string(userId);

    if (mysql_query(db.getConnection(), query.c_str())) {
        cerr << "Show loans query failed: " << mysql_error(db.getConnection()) << endl;
        return;
    }

    MYSQL_RES* result = mysql_store_result(db.getConnection());
    if (result == nullptr) {
        cerr << "Failed to store results." << endl;
        return;
    }

    MYSQL_FIELD* fields = mysql_fetch_fields(result);
    int numFields = mysql_num_fields(result);

    cout << "\n----------------------------------------\n";
    for (int i = 0; i < numFields; i++) {
        cout << fields[i].name << "\t";
    }
    cout << "\n----------------------------------------\n";

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(result))) {
        for (int i = 0; i < numFields; i++) {
            cout << (row[i] ? row[i] : "NULL") << "\t";
        }
        cout << endl;
    }
    cout << "----------------------------------------\n";

    mysql_free_result(result);
}
