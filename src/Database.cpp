#include "Database.h"
#include <fstream>
#include <cstring>

Database::Database()
    : bookdata("book", "isbn_index","bookname", "bookname_index","author", "author_index","keyword", "keyword_index"),
      accountdata("account", "account_index"),journal("payment", "operation") {
    accountdata.init();
}

bool Database::checkAccount(std::string userID, std::string password) {
    return (accountdata.checkPassword(userID, password));
};

Account Database::getAccount(std::string userID) {
    Account account{};
    accountdata.find(userID, account);
    return account;
}

bool Database::change_Password(std::string userID, std::string password, std::string newPassword, bool tag) {
    if (!tag && !checkAccount(userID, password)) return false;
    return (accountdata.changePassword(userID, newPassword));
    //日志操作
}
bool Database::addAccount(std::string userID, std::string password,int privilege, std::string username) {
    return (accountdata.addAccount(userID, password, privilege, username));
    //日志操作
};
bool Database::deleteAccount(std::string userID) {
    return (accountdata.deleteAccount(userID));
    //日志操作
};
bool Database::ISBN_queryBook(std::string isbn, Book& target) {
    target = bookdata.search(isbn);
    if (target.ISBN_len == 0)return false;
    return true;
};
std::vector<Book> Database::Bookname_queryBook(std::string bookname) {
    return bookdata.bookname_search(bookname);
};
std::vector<Book> Database::Author_queryBook(std::string author) {
    return bookdata.author_search(author);
};
std::vector<Book> Database::Keyword_queryBook(std::string keyword) {
    return bookdata.keyword_search(keyword);
};
bool Database::buyBook(std::string isbn, int quantity, double& totalprice) {
    Book book{};
    if (!ISBN_queryBook(isbn, book)) return false;
    if (book.stock < quantity) return false;
    totalprice = book.price * quantity;
    bookdata.purchase(isbn, quantity);
    journal.add_payment(totalprice);
    return true;
}
void Database::modifyBook(Book book, Book newbook) {
    bookdata.update(book, newbook);
}
void Database::import(std::string isbn, int quantity, double totalcost) {
    Book book{};
    if (!ISBN_queryBook(isbn, book)) {
        Book newbook = make_book(isbn);
        newbook.stock = quantity;
        bookdata.update(book, newbook);
    }else {
        bookdata.purchase(isbn, -quantity);
    }
    journal.add_payment(-totalcost);
}

int Database::getCount() {
    return journal.getcount();
}

payrecord Database::getpay(int count) {
    return journal.calc_payment(count);
}

std::vector<Book> Database::getAll() {
    return bookdata.get_all();
}

void Database::insertBook(Book book) {
    bookdata.insert(book);
}
