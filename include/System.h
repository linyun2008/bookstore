#ifndef BOOKSTORE_SYSTEM_H
#define BOOKSTORE_SYSTEM_H
#include "Database.h"
#include <vector>
class System {
private:
    Database database;
    std::vector<Account> log_stack;
    std::vector<Book> book_stack;
    Account cnt_account;
    Book cnt_book;
    void updateselect();
public:
    System();
    Account getAccount();
    int getAuthority();
    bool login(std::string userId, std::string password, bool tag);
    bool logout();
    bool isLoggedIn(std::string userId);
    bool selectBook(std::string isbn);
    bool registerAccount(std::string userId, std::string password, std::string username);
    bool changePassword(std::string userId, std::string currentPassword, std::string newPassword);
    bool addAccount(std::string userId, std::string password, int privilege, std::string username);
    bool deleteAccount(std::string userId);
    bool buyBook(std::string isbn, int quantity);
    bool modifyBook(Book newbook);
    bool importBook(int quantity, double totalCost);
    bool showFinance(int count, bool hasCount);
    bool show(std::string method, std::string key = "");
    Book getSelect();
};
#endif //BOOKSTORE_SYSTEM_H
