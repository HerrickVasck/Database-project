#include <iostream>
#include <limits>
#include "DatabaseManager.h"
#include "UserManager.h"
#include "BookManager.h"
#include "LoanManager.h"

using namespace std;

int main() {
    string dbPassword;

    cout << "Enter your MySQL root password: ";
    getline(cin, dbPassword);

    DatabaseManager db("localhost", "root", dbPassword, "LibraryManagementDB", 3306);

    if (!db.connect()) {
        cout << "Could not connect to database. Exiting." << endl;
        return 1;
    }

    UserManager userManager(db);
    BookManager bookManager(db);
    LoanManager loanManager(db);

    int loggedInUserId = -1;
    int roleId = -1;
    int choice;

    do {
        cout << "\n========== Library Management System ==========\n";
        cout << "1. Login\n";
        cout << "2. Create Member Account\n";
        cout << "3. Search by Title\n";
        cout << "4. Search by Author\n";
        cout << "5. Search by Genre\n";
        cout << "6. Search by ISBN\n";
        cout << "7. Show Available Copies\n";
        cout << "8. Borrow Book\n";
        cout << "9. Return Book\n";
        cout << "10. Show My Loans\n";
        cout << "11. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input." << endl;
            continue;
        }

        switch (choice) {
            case 1:
                loggedInUserId = userManager.login();
                if (loggedInUserId != -1) {
                    roleId = userManager.getRoleId(loggedInUserId);
                    cout << "Role ID: " << roleId << endl;
                }
                break;

            case 2:
                userManager.createAccount();
                break;

            case 3:
                bookManager.searchByTitle();
                break;

            case 4:
                bookManager.searchByAuthor();
                break;

            case 5:
                bookManager.searchByGenre();
                break;

            case 6:
                bookManager.searchByISBN();
                break;

            case 7:
                bookManager.showAvailableCopies();
                break;

            case 8:
                if (loggedInUserId == -1) {
                    cout << "Please login first." << endl;
                } else {
                    loanManager.borrowBook(loggedInUserId, 2);
                }
                break;

            case 9:
                if (loggedInUserId == -1) {
                    cout << "Please login first." << endl;
                } else {
                    loanManager.returnBook();
                }
                break;

            case 10:
                if (loggedInUserId == -1) {
                    cout << "Please login first." << endl;
                } else {
                    loanManager.showUserLoans(loggedInUserId);
                }
                break;

            case 11:
                cout << "Exiting program." << endl;
                break;

            default:
                cout << "Invalid choice." << endl;
        }

    } while (choice != 11);

    return 0;
}
