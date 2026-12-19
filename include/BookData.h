#ifndef BOOKSTORE_BOOKDATA_H
#define BOOKSTORE_BOOKDATA_H
#include <cstring>
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using ll = long long;
const int capacity = 64;
struct Book {
    char ISBN[20];
    char Bookname[60];
    char Author[60];
    char keyword[60];
    int ISBN_len;
    int Bookname_len;
    int Author_len;
    int keyword_len;
    int stock;
    double price;
};
Book make_book(std::string isbn, std::string bookname = "", std::string author = "", std::string keyword = "") {
    Book book{};
    book.ISBN_len = isbn.size();
    memcpy(book.ISBN, isbn.c_str(), book.ISBN_len);
    book.Bookname_len = bookname.size();
    memcpy(book.Bookname, bookname.c_str(), bookname.size());
    book.Author_len = author.size();
    memcpy(book.Author, author.c_str(), author.size());
    book.keyword_len = keyword.size();
    memcpy(book.keyword, keyword.c_str(), keyword.size());
    return book;
};
struct Bookname_record {
    char Bookname[60];
    char ISBN[20];
    int len;
    int ISBN_len;
};
struct Author_record {
    char Author[60];
    char ISBN[20];
    int len;
    int ISBN_len;
};
struct Keyword_record {
    char keyword[60];
    char ISBN[20];
    int len;
    int ISBN_len;
};





struct Header {
    int size;
    int real_size;
    int head_num;
    int head_free_num;
};



struct BookBlock {
    ll next;
    Book map[capacity + 3];
    ll size;
};
struct BooknameBlock {
    ll next;
    Bookname_record map[capacity + 3];
    ll size;
};
struct AuthorBlock {
    ll next;
    Author_record map[capacity + 3];
    ll size;
};
struct KeywordBlock {
    ll next;
    Keyword_record map[capacity + 3];
    ll size;
};





struct ISBN_index {
    Book min_ISBN;
    ll id;
};
struct Bookname_index {
    Bookname_record min_BOOKNAME;
    ll id;
};
struct Author_index {
    Author_record min_AUTHOR;
    ll id;
};
struct Keyword_index {
    Keyword_record min_KEYWORD;
    ll id;
};





class BookData {
private:
    std::fstream Book_file_;
    std::fstream ISBN_index_;
    std::fstream Bookname_file_;
    std::fstream Bookname_index_;
    std::fstream Author_file_;
    std::fstream Author_index_;
    std::fstream Keyword_file_;
    std::fstream Keyword_index_;

    std::string Book_path_;
    std::string ISBN_path_;
    std::string Bookname_file_path_;
    std::string Bookname_path_;
    std::string Author_file_path_;
    std::string Author_path_;
    std::string Keyword_file_path_;
    std::string Keyword_path_;

    Header Book_Head;
    Header Bookname_Head;
    Header Author_Head;
    Header Keyword_Head;
    /*void read_ready(std::fstream& f, ll x);
    void write_ready(std::fstream& f, ll x);
    static ll book_pose(ll x);
    static ll isbn_pose(ll x);
    static ll bookname_pose(ll x);
    static ll author_pose(ll x);
    static ll keyword_pose(ll x);*/
    void open_init();
    BookBlock read_book(ll x);
    void write_book(ll x, BookBlock book);
    ISBN_index read_isbn_index(ll x);
    void write_isbn_index(ll x, ISBN_index isbn);

    BooknameBlock read_bookname(ll x);
    void write_bookname(ll x, BooknameBlock bookname);
    Bookname_index read_bookname_index(ll x);
    void write_bookname_index(ll x, Bookname_index bookname);

    AuthorBlock read_author(ll x);
    void write_author(ll x, AuthorBlock author);
    Author_index read_author_index(ll x);
    void write_author_index(ll x, Author_index author);

    KeywordBlock read_keyword(ll x);
    void write_keyword(ll x, KeywordBlock keyword);
    Keyword_index read_keyword_index(ll x);
    void write_keyword_index(ll x, Keyword_index keyword);

    int isbn_locate(const Book &book,int n);
    int bookname_locate(const Bookname_record &book,int n);
    int author_locate(const Author_record &book,int n);
    int keyword_locate(const Keyword_record &record,int n);


    void isbn_index_add(ll tag, ISBN_index isbn);
    void isbn_index_erase(ll tag);
    void bookname_index_add(ll tag, Bookname_index bookname);
    void bookname_index_erase(ll tag);
    void author_index_add(ll tag, Author_index author);
    void author_index_erase(ll tag);
    void keyword_index_add(ll tag, Keyword_index keyword);
    void keyword_index_erase(ll tag);


    void BookRelease(ll tag, BookBlock& block);
    void BooknameRelease(ll tag, BooknameBlock& name);
    void AuthorRelease(ll tag, AuthorBlock& author);
    void KeywordRelease(ll tag, KeywordBlock& keyword);


    int BookBlock_alloc(BookBlock& block);
    int BooknameBlock_alloc(BooknameBlock& booknameblock);
    int AuthorBlock_alloc(AuthorBlock& authorblock);
    int KeywordBlock_alloc(KeywordBlock& keywordblock);


    void BookBlock_split(ll tag, ll index_pose, BookBlock& block);
    void BooknameBlock_split(ll tag, ll index_pose, BooknameBlock& booknameblock);
    void AuthorBlock_split(ll tag, ll index_pose, AuthorBlock& authorblock);
    void KeywordBlock_split(ll tag, ll index_pose, KeywordBlock& keywordblock);


    void BookBlock_merge(ll tag, ll index_pose, BookBlock& block);
    void BooknameBlock_merge(ll tag, ll index_pose, BooknameBlock& booknameblock);
    void AuthorBlock_merge(ll tag, ll index_pose, AuthorBlock& authorblock);
    void KeywordBlock_merge(ll tag, ll index_pose, KeywordBlock& keywordblock);

public:
    BookData(const std::string& Book_path, const std::string& ISBN_path, const std::string& Bookname_file_path, const std::string& Bookname_path, const std::string& Author_file_path, const std::string& Author_path, const std::string& Keyword_file_path, const std::string& Keyword_path);
    ~BookData();

    std::vector<Keyword_record> keyword_analyze(Book& book);


    void insert(Book book);
    void erase(Book book);
    ll findbook(Book book);
    void bookname_insert(std::string bookname, std::string isbn);
    void bookname_erase(std::string bookname, std::string isbn);
    std::vector<Bookname_record> bookname_find(std::string bookname);
    void author_insert(std::string author, std::string isbn);
    void author_erase(std::string author, std::string isbn);
    std::vector<Author_record> author_find(std::string author);
    void keyword_insert(std::string keyword, std::string isbn);
    void keyword_erase(std::string keyword, std::string isbn);
    std::vector<Keyword_record> keyword_find(std::string keyword);

    void purchase(std::string isbn, int quantity);
    void update(Book& book, Book& newbook);
    Book search(std::string isbn);
    std::vector<Book> bookname_search(std::string bookname);
    std::vector<Book> author_search(std::string author);
    std::vector<Book> keyword_search(std::string keyword);
    std::vector<Book> get_all();
};
#endif //BOOKSTORE_BOOKDATA_H
