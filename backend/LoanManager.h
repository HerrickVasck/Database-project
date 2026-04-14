#ifndef LOANMANAGER_H
#define LOANMANAGER_H

#include "DatabaseManager.h"

class LoanManager {
private:
    DatabaseManager& db;

public:
    LoanManager(DatabaseManager& databaseManager);

    void borrowBook(int userId, int librarianId);
    void returnBook();
    void showUserLoans(int userId);
};

#endif
