#include "System.h"
#include <iomanip>
#include <algorithm>
System::System() : database(), log_stack(), book_stack(), cnt_account{}, cnt_book{} {
}
Account System::getAccount() {
    return cnt_account;
};
int System::getAuthority() {
    return cnt_account.privilege;
};
void System::updateselect() {
    for (int i = 0 ; i < book_stack.size(); i++) {
        if (book_stack[i].ISBN_len == 0) continue;
        std::string isbn(book_stack[i].ISBN, book_stack[i].ISBN_len);
        Book book{};
        if (database.ISBN_queryBook(isbn, book)) {
            book_stack[i] = book;
        }
    }
    if (!book_stack.empty()) {
        cnt_book = book_stack.back();
    }
}
bool System::login(std::string userId, std::string password, bool tag) {
    Account account = database.getAccount(userId);
    if (account.userid_len == 0) return false;
    if (getAuthority() <= account.privilege && !tag) return false;
    if (!database.checkAccount(userId, password) && tag) return false;
    log_stack.push_back(account);
    cnt_account = account;
    book_stack.push_back(Book{});
    cnt_book = Book{};
    return true;
};
bool System::logout() {
    if (log_stack.empty()) return false;
    log_stack.pop_back();
    book_stack.pop_back();
    if (log_stack.empty()) {
        cnt_account = Account{};
        cnt_book = Book{};
    }else {
        cnt_account = log_stack.back();
        cnt_book = book_stack.back();
    }
    return true;
};
bool System::isLoggedIn(std::string userId) {
    for (auto p : log_stack) {
        std::string s(p.userid, p.userid_len);
        if (s == userId) return true;
    }
    return false;
};
bool System::selectBook(std::string isbn) {
    if (getAuthority() < 3) return false;
    if (isbn.empty()) return false;
    Book book{};
    if (!database.ISBN_queryBook(isbn, book)) {
        book = make_book(isbn);
        database.insertBook(book);
    }
    cnt_book = book;
    if (!book_stack.empty()) {
        book_stack.back() = book;
    }
    return true;
};
bool System::registerAccount(std::string isbn, std::string password, std::string username) {
    return database.addAccount(isbn, password, 1, username);
};
bool System::changePassword(std::string userId, std::string currentPassword, std::string newPassword) {
    if (getAuthority() < 1 ) return false;
    Account account = database.getAccount(userId);
    if (account.userid_len == 0) return false;
    bool tag = (getAuthority() == 7) && (currentPassword.size() == 0);
    return database.change_Password(userId, currentPassword, newPassword, tag);
};

bool System::addAccount(std::string userId, std::string password, int privilege, std::string username) {
    if (getAuthority() < 3) return false;
    if (privilege != 1 && privilege != 3 && privilege != 7) return false;
    if (privilege >= getAuthority()) return false;
    return database.addAccount(userId, password, privilege, username);
}

bool System::deleteAccount(std::string userId) {
    if (getAuthority() < 7) return false;
    Account account = database.getAccount(userId);
    if (account.userid_len == 0) return false;
    if (isLoggedIn(userId)) return false;
    return database.deleteAccount(userId);
};

bool System::buyBook(std::string isbn, int quantity) {
    if (getAuthority() < 1 || quantity <= 0) return false;
    double totalPrice = 0;
    if (!database.buyBook(isbn, quantity, totalPrice)) return false;
    updateselect();
    std::cout << std::fixed << std::setprecision(2)<< totalPrice << '\n';
    return true;
};

bool System::modifyBook(Book newbook) {
    if (getAuthority() < 3) return false;
    if (cnt_book.ISBN_len == 0) return false;
    std::string oldIsbn(cnt_book.ISBN, cnt_book.ISBN_len);
    std::string newIsbn(newbook.ISBN, newbook.ISBN_len);
    if (oldIsbn != newIsbn) {
        Book book{};
        if (database.ISBN_queryBook(newIsbn, book)) return false;
    }
    database.modifyBook(cnt_book, newbook);
    for (auto& p : book_stack) {
        if (p.ISBN_len == 0) continue;
        std::string isbn(p.ISBN, p.ISBN_len);
        if (isbn == oldIsbn) {
            p = newbook;
        }
    }
    cnt_book = newbook;
    if (!book_stack.empty()) {
        book_stack.back() = newbook;
    }
    updateselect();
    return true;
};

bool System::importBook(int quantity, double totalCost) {
    if (cnt_book.stock + quantity < 0) return false;
    if (getAuthority() < 3) return false;
    if (quantity <= 0 || totalCost <= 0) return false;
    if (cnt_book.ISBN_len == 0) return false;
    std::string isbn(cnt_book.ISBN, cnt_book.ISBN_len);
    database.import(isbn, quantity, totalCost);
    cnt_book.stock += quantity;
    updateselect();
    return true;
};

bool System::showFinance(int count, bool tag) {
    if (getAuthority() < 7) return false;
    int totalcount = database.getCount();
    if (tag) {
        if (count < 0) return false;
        if (count == 0) {
            std::cout << '\n';
            return true;
        }
        if (count > totalcount) return false;
    } else {
        count = totalcount;
    }
    payrecord result = database.getpay(count);
    std::cout << "+ " << std::fixed << std::setprecision(2) << result.income << " - " << result.cost << '\n';
    return true;
};

bool System::show(std::string method, std::string key) {
    if (getAuthority() < 1) return false;
    if (method != "all" && key.size() == 0) return false;
    std::vector<Book> ans;
    if (method == "all") {
        ans = database.getAll();
    } else if (method == "isbn") {
        Book book{};
        if (database.ISBN_queryBook(key, book)) {
            ans.push_back(book);
        }
    } else if (method == "bookname") {
        ans = database.Bookname_queryBook(key);
    } else if (method == "author") {
        ans = database.Author_queryBook(key);
    } else if (method == "keyword") {
        ans = database.Keyword_queryBook(key);
    }
    std::sort(ans.begin(), ans.end(), [](const Book& a, const Book& b) {
        std::string as(a.ISBN, a.ISBN_len);
        std::string bs(b.ISBN, b.ISBN_len);
        return as < bs;
    });
    if (ans.empty()) {
        std::cout << '\n';
        return true;
    }
    for (const Book& book : ans) {
        std::cout << std::string(book.ISBN, book.ISBN_len) << '\t' << std::string(book.Bookname, book.Bookname_len) << '\t' << std::string(book.Author, book.Author_len) << '\t' << std::string(book.keyword, book.keyword_len) << '\t' << std::fixed << std::setprecision(2) << book.price << '\t' << book.stock << '\n';
    }
    return true;
}

Book System::getSelect() {
    return cnt_book;
}
