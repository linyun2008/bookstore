#ifndef BOOKSTORE_DATABASE_H
#define BOOKSTORE_DATABASE_H
#include <iostream>
#include <fstream>
#include "BookData.h"
#include "AccountData.h"
#include "Journal.h"
class Database {
private:
    BookData bookdata;
    AccountData accountdata;
    Journal journal;
public:
    Database();
    bool checkAccount(std::string userID, std::string password);
    Account getAccount(std::string userID);
    bool change_Password(std::string userID, std::string password,std::string newPassword, bool tag);
    bool addAccount(std::string userID, std::string password,int privilege, std::string username);
    bool deleteAccount(std::string userID);
    bool ISBN_queryBook(std::string isbn, Book& target);
    std::vector<Book> Bookname_queryBook(std::string bookname);
    std::vector<Book> Author_queryBook(std::string author);
    std::vector<Book> Keyword_queryBook(std::string keyword);
    bool buyBook(std::string isbn, int quantity, double& totalprice);
    void modifyBook(Book book, Book newBook);
    void import(std::string isbn, int quantity, double totalcost);
    int getCount();
    payrecord getpay(int count);
    std::vector<Book> getAll();
    void insertBook(Book book);
};
#endif //BOOKSTORE_DATABASE_H
