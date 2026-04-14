#include "UserManager.h"
#include <iostream>
#include <limits>

using namespace std;

UserManager::UserManager(DatabaseManager& databaseManager) : db(databaseManager) {}

int UserManager::login() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string username, password;

    cout << "Username: ";
    getline(cin, username);

    cout << "Password: ";
    getline(cin, password);

    string query =
        "SELECT user_id FROM users WHERE username = '" + username +
        "' AND password = '" + password + "' AND account_status = 'active'";

    if (mysql_query(db.getConnection(), query.c_str())) {
        cerr << "Login query failed: " << mysql_error(db.getConnection()) << endl;
        return -1;
    }

    MYSQL_RES* result = mysql_store_result(db.getConnection());
    if (result == nullptr) {
        cerr << "Failed to store login result." << endl;
        return -1;
    }

    MYSQL_ROW row = mysql_fetch_row(result);

    if (row == nullptr) {
        cout << "Invalid login." << endl;
        mysql_free_result(result);
        return -1;
    }

    int userId = stoi(row[0]);
    mysql_free_result(result);

    cout << "Login successful. User ID: " << userId << endl;
    return userId;
}

int UserManager::getRoleId(int userId) {
    string query = "SELECT role_id FROM users WHERE user_id = " + to_string(userId);

    if (mysql_query(db.getConnection(), query.c_str())) {
        cerr << "Role query failed: " << mysql_error(db.getConnection()) << endl;
        return -1;
    }

    MYSQL_RES* result = mysql_store_result(db.getConnection());
    if (result == nullptr) {
        cerr << "Failed to store role result." << endl;
        return -1;
    }

    MYSQL_ROW row = mysql_fetch_row(result);

    if (row == nullptr) {
        mysql_free_result(result);
        return -1;
    }

    int roleId = stoi(row[0]);
    mysql_free_result(result);
    return roleId;
}

void UserManager::createAccount() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string fullName, address, phone, email, username, password;

    cout << "Full name: ";
    getline(cin, fullName);

    cout << "Address: ";
    getline(cin, address);

    cout << "Phone: ";
    getline(cin, phone);

    cout << "Email: ";
    getline(cin, email);

    cout << "Username: ";
    getline(cin, username);

    cout << "Password: ";
    getline(cin, password);

    string query =
        "INSERT INTO users (full_name, address, phone, email, username, password, role_id, account_status) VALUES ('" +
        fullName + "', '" + address + "', '" + phone + "', '" + email + "', '" + username + "', '" + password + "', 3, 'active')";

    if (mysql_query(db.getConnection(), query.c_str())) {
        cerr << "Create account failed: " << mysql_error(db.getConnection()) << endl;
        return;
    }

    cout << "Member account created successfully." << endl;
}
