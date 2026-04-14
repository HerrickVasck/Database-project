#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <mysql/mysql.h>
#include <string>

class DatabaseManager {
private:
    MYSQL* conn;
    std::string host;
    std::string user;
    std::string password;
    std::string database;
    unsigned int port;

public:
    DatabaseManager(
        const std::string& host = "localhost",
        const std::string& user = "root",
        const std::string& password = "",
        const std::string& database = "LibraryManagementDB",
        unsigned int port = 3306
    );

    ~DatabaseManager();

    bool connect();
    void disconnect();
    MYSQL* getConnection();
    bool isConnected() const;
};

#endif
