#ifndef USERMANAGER_H
#define USERMANAGER_H

#include "DatabaseManager.h"
#include <string>

class UserManager {
private:
    DatabaseManager& db;

public:
    UserManager(DatabaseManager& databaseManager);

    int login();
    int getRoleId(int userId);
    void createAccount();
};

#endif
