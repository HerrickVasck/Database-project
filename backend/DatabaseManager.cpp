#include "DatabaseManager.h"
#include <iostream>

using namespace std;

DatabaseManager::DatabaseManager(const string& host, const string& user, const string& password, const string& database, unsigned int port)
    : conn(nullptr), host(host), user(user), password(password), database(database), port(port) {
}

DatabaseManager::~DatabaseManager() {
    disconnect();
}

bool DatabaseManager::connect() {
    conn = mysql_init(nullptr);

    if (conn == nullptr) {
        cerr << "mysql_init() failed." << endl;
        return false;
    }

    if (mysql_real_connect(conn, host.c_str(), user.c_str(), password.c_str(), database.c_str(), port, nullptr, 0) == nullptr) {
        cerr << "MySQL connection failed: " << mysql_error(conn) << endl;
        mysql_close(conn);
        conn = nullptr;
        return false;
    }

    cout << "Connected to MySQL database successfully." << endl;
    return true;
}

void DatabaseManager::disconnect() {
    if (conn != nullptr) {
        mysql_close(conn);
        conn = nullptr;
        cout << "Disconnected from MySQL database." << endl;
    }
}

MYSQL* DatabaseManager::getConnection() {
    return conn;
}

bool DatabaseManager::isConnected() const {
    return conn != nullptr;
}
