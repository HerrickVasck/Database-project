#ifndef BOOKMANAGER_H
#define BOOKMANAGER_H

#include "DatabaseManager.h"
#include <string>

class BookManager {
private:
    DatabaseManager& db;

public:
    BookManager(DatabaseManager& databaseManager);

    void searchByTitle();
    void searchByAuthor();
    void searchByGenre();
    void searchByISBN();
    void showAvailableCopies();
};

#endif
