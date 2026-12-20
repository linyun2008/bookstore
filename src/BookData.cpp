#include "BookData.h"

#include <algorithm>
#include <cstring>

BookData::BookData(const std::string& Book_path, const std::string& ISBN_path, const std::string& Bookname_file_path, const std::string& Bookname_path, const std::string& Author_file_path, const std::string& Author_path, const std::string& Keyword_file_path, const std::string& Keyword_path) {
    Book_path_ = Book_path;
    ISBN_path_ = ISBN_path;
    Bookname_file_path_ = Bookname_file_path;
    Bookname_path_ = Bookname_path;
    Author_file_path_ = Author_file_path;
    Author_path_ = Author_path;
    Keyword_file_path_ = Keyword_file_path;
    Keyword_path_ = Keyword_path;
    open_init();
    Book_file_.seekg(0);
    Book_file_.read(reinterpret_cast<char*>(&Book_Head), sizeof(Header));
    Bookname_file_.seekg(0);
    Bookname_file_.read(reinterpret_cast<char*>(&Bookname_Head), sizeof(Header));
    Author_file_.seekg(0);
    Author_file_.read(reinterpret_cast<char*>(&Author_Head), sizeof(Header));
    Keyword_file_.seekg(0);
    Keyword_file_.read(reinterpret_cast<char*>(&Keyword_Head), sizeof(Header));
}
BookData::~BookData() {
    Book_file_.seekp(0);
    Book_file_.write(reinterpret_cast<char*>(&Book_Head), sizeof(Header));
    Bookname_file_.seekp(0);
    Bookname_file_.write(reinterpret_cast<char*>(&Bookname_Head), sizeof(Header));
    Author_file_.seekp(0);
    Author_file_.write(reinterpret_cast<char*>(&Author_Head), sizeof(Header));
    Keyword_file_.seekp(0);
    Keyword_file_.write(reinterpret_cast<char*>(&Keyword_Head), sizeof(Header));

    Book_file_.close();
    ISBN_index_.close();
    Bookname_file_.close();
    Bookname_index_.close();
    Author_file_.close();
    Author_index_.close();
    Keyword_file_.close();
    Keyword_index_.close();
}

//可能的用于初始化的函数
Header make_header() {
    Header head{};
    head.size = 1;
    head.real_size = 0;
    head.head_num = 0;
    head.head_free_num = -1;
    return head;
}
Book make_book(std::string isbn, std::string bookname, std::string author, std::string keyword) {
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
Bookname_record make_bookname_record(std::string bookname, std::string isbn) {
    Bookname_record bookname_record{};
    bookname_record.len = bookname.size();
    memcpy(bookname_record.Bookname, bookname.c_str(), bookname.size());
    bookname_record.ISBN_len = isbn.size();
    memcpy(bookname_record.ISBN, isbn.c_str(), isbn.size());
    return bookname_record;
};
Author_record make_author_record(std::string author, std::string isbn) {
    Author_record author_record{};
    author_record.len = author.size();
    memcpy(author_record.Author, author.c_str(), author.size());
    author_record.ISBN_len = isbn.size();
    memcpy(author_record.ISBN, isbn.c_str(), isbn.size());
    return author_record;
}
Keyword_record make_keyword_record(std::string keyword, std::string isbn) {
    Keyword_record keyword_record{};
    keyword_record.len = keyword.size();
    memcpy(keyword_record.keyword, keyword.c_str(), keyword.size());
    keyword_record.ISBN_len = isbn.size();
    memcpy(keyword_record.ISBN, isbn.c_str(), isbn.size());
    return keyword_record;
}
BookBlock make_bookblock() {
    BookBlock block{};
    std::memset(&block, 0, sizeof(block));
    block.next = -1;
    return block;
}
BooknameBlock make_booknameblock() {
    BooknameBlock block{};
    std::memset(&block, 0, sizeof(block));
    block.next = -1;
    return block;
}
AuthorBlock make_authorblock() {
    AuthorBlock block{};
    std::memset(&block, 0, sizeof(block));
    block.next = -1;
    return block;
}
KeywordBlock make_keywordblock() {
    KeywordBlock block{};
    std::memset(&block, 0, sizeof(block));
    block.next = -1;
    return block;
}

//读写就绪
void read_ready(std::fstream &f, ll x) {
    f.clear();
    f.seekg(x);
}
void write_ready(std::fstream &f, ll x) {
    f.clear();
    f.seekp(x);
}

//获取标号对应的具体位置
ll book_pose(ll x) {
    return x * sizeof(BookBlock) + sizeof(Header);
}
ll isbn_pose(ll x) {
    return x * sizeof(ISBN_index);
}
ll bookname_pose(ll x) {
    return x * sizeof(BooknameBlock) + sizeof(Header);
}
ll bookname_index_pose(ll x) {
    return x * sizeof(Bookname_index);
}
ll author_pose(ll x) {
    return x * sizeof(AuthorBlock) + sizeof(Header);
}
ll author_index_pose(ll x) {
    return x * sizeof(Author_index);
}
ll keyword_pose(ll x) {
    return x * sizeof(KeywordBlock) + sizeof(Header);
}
ll keyword_index_pose(ll x) {
    return x * sizeof(Keyword_index);
}

//所有对文件的读写函数
BookBlock BookData::read_book(ll x) {
    read_ready(Book_file_, book_pose(x));
    BookBlock block{};
    Book_file_.read(reinterpret_cast<char*>(&block), sizeof(block));
    return block;
};
void BookData::write_book(ll x, BookBlock book) {
    write_ready(Book_file_, book_pose(x));
    Book_file_.write(reinterpret_cast<char*>(&book), sizeof(book));
};
ISBN_index BookData::read_isbn_index(ll x) {
    read_ready(ISBN_index_, isbn_pose(x));
    ISBN_index isbn{};
    ISBN_index_.read(reinterpret_cast<char*>(&isbn), sizeof(isbn));
    return isbn;
};
void BookData::write_isbn_index(ll x, ISBN_index isbn) {
    write_ready(ISBN_index_, isbn_pose(x));
    ISBN_index_.write(reinterpret_cast<char*>(&isbn), sizeof(isbn));
};
BooknameBlock BookData::read_bookname(ll x) {
    read_ready(Bookname_file_, bookname_pose(x));
    BooknameBlock block{};
    Bookname_file_.read(reinterpret_cast<char*>(&block), sizeof(block));
    return block;
}
void BookData::write_bookname(ll x, BooknameBlock block) {
    write_ready(Bookname_file_, bookname_pose(x));
    Bookname_file_.write(reinterpret_cast<char*>(&block), sizeof(block));
}
Bookname_index BookData::read_bookname_index(ll x) {
    read_ready(Bookname_index_, bookname_index_pose(x));
    Bookname_index bookname{};
    Bookname_index_.read(reinterpret_cast<char*>(&bookname), sizeof(bookname));
    return bookname;
};
void BookData::write_bookname_index(ll x, Bookname_index bookname) {
    write_ready(Bookname_index_, bookname_index_pose(x));
    Bookname_index_.write(reinterpret_cast<char*>(&bookname), sizeof(bookname));
};
AuthorBlock BookData::read_author(ll x) {
    read_ready(Author_file_, author_pose(x));
    AuthorBlock block{};
    Author_file_.read(reinterpret_cast<char*>(&block), sizeof(block));
    return block;
}
void BookData::write_author(ll x, AuthorBlock block) {
    write_ready(Author_file_, author_pose(x));
    Author_file_.write(reinterpret_cast<char*>(&block), sizeof(block));
}
Author_index BookData::read_author_index(ll x) {
    read_ready(Author_index_, author_index_pose(x));
    Author_index author{};
    Author_index_.read(reinterpret_cast<char*>(&author), sizeof(author));
    return author;
};
void BookData::write_author_index(ll x, Author_index author) {
    write_ready(Author_index_, author_index_pose(x));
    Author_index_.write(reinterpret_cast<char*>(&author), sizeof(author));
};

KeywordBlock BookData::read_keyword(ll x) {
    read_ready(Keyword_file_, keyword_pose(x));
    KeywordBlock block{};
    Keyword_file_.read(reinterpret_cast<char*>(&block), sizeof(block));
    return block;
}
void BookData::write_keyword(ll x, KeywordBlock block) {
    write_ready(Keyword_file_, keyword_pose(x));
    Keyword_file_.write(reinterpret_cast<char*>(&block), sizeof(block));
}
Keyword_index BookData::read_keyword_index(ll x) {
    read_ready(Keyword_index_, keyword_index_pose(x));
    Keyword_index keyword{};
    Keyword_index_.read(reinterpret_cast<char*>(&keyword), sizeof(keyword));
    return keyword;
};
void BookData::write_keyword_index(ll x, Keyword_index keyword) {
    write_ready(Keyword_index_, keyword_index_pose(x));
    Keyword_index_.write(reinterpret_cast<char*>(&keyword), sizeof(keyword));
};

//关键词拆解
std::vector<Keyword_record> BookData::keyword_analyze(Book &book) {
    std::vector<Keyword_record> result;
    std::string s;
    for (int i = 0; i < book.keyword_len; i++) {
        if (book.keyword[i] == '\0') break;
        if (book.keyword[i] == '|') {
            Keyword_record p = make_keyword_record(s,std::string(book.ISBN, book.ISBN_len));
            s = "";
            result.push_back(p);
        }else {
            s += book.keyword[i];
        }
    }
    if (!s.empty()) {
        result.push_back(make_keyword_record(s, std::string(book.ISBN, book.ISBN_len)));
    }
    return result;
}

//初始化
void BookData::open_init() {
    bool book_open = false, isbn_open = false, booknamefile_open = false, bookname_open = false, authorfile_open = false, author_open = false, keywordfile_open = false, keyword_open = false;
    if (true) {
        std::fstream p1(Book_path_, std::ios::in | std::ios::out | std::ios::binary);
        if (p1) {
            p1.seekg(0,std::ios::end);
            ll size = p1.tellg();
            if (size > 0) book_open = true;
        }
        std::fstream q1(ISBN_path_, std::ios::in | std::ios::out | std::ios::binary);
        if (q1) {
            isbn_open = true;
        }
        std::fstream p2(Bookname_file_path_, std::ios::in | std::ios::out | std::ios::binary);
        if (p2) {
            p2.seekg(0,std::ios::end);
            ll size = p2.tellg();
            if (size > 0) booknamefile_open = true;
        }
        std::fstream q2(Bookname_path_, std::ios::in | std::ios::out | std::ios::binary);
        if (q2) {
            bookname_open = true;
        }
        std::fstream p3(Author_file_path_, std::ios::in | std::ios::binary);
        if (p3) {
            p3.seekg(0,std::ios::end);
            ll size = p3.tellg();
            if (size > 0) authorfile_open = true;
        }
        std::fstream q3(Author_path_, std::ios::in | std::ios::out | std::ios::binary);
        if (q3) {
            author_open = true;
        }
        std::fstream p4(Keyword_file_path_, std::ios::in | std::ios::binary);
        if (p4) {
            p4.seekg(0,std::ios::end);
            ll size = p4.tellg();
            if (size > 0) keywordfile_open = true;
        }
        std::fstream q4(Keyword_path_, std::ios::in | std::ios::out | std::ios::binary);
        if (q4) {
            keyword_open = true;
        }
    }
    if (!book_open | !isbn_open | !booknamefile_open | !bookname_open | !authorfile_open | !author_open | !keywordfile_open | !keyword_open) {
        std::fstream new1(Book_path_, std::ios::in | std::ios::out | std::ios::binary | std::ios::trunc);
        Book_Head = make_header();
        new1.write(reinterpret_cast<char*>(&Book_Head), sizeof(Header));
        BookBlock bookblock = make_bookblock();
        new1.write(reinterpret_cast<char*>(&bookblock), sizeof(bookblock));
        std::fstream new2(ISBN_path_, std::ios::in | std::ios::out | std::ios::binary | std::ios::trunc);

        std::fstream new3(Bookname_file_path_, std::ios::in | std::ios::out | std::ios::binary | std::ios::trunc);
        Bookname_Head = make_header();
        new3.write(reinterpret_cast<char*>(&Bookname_Head), sizeof(Header));
        BooknameBlock booknameblock = make_booknameblock();
        new3.write(reinterpret_cast<char*>(&booknameblock), sizeof(booknameblock));
        std::fstream new4(Bookname_path_, std::ios::in | std::ios::out | std::ios::binary | std::ios::trunc);

        std::fstream new5(Author_file_path_, std::ios::in | std::ios::out | std::ios::binary | std::ios::trunc);
        Author_Head = make_header();
        new5.write(reinterpret_cast<char*>(&Author_Head), sizeof(Header));
        AuthorBlock authorblock = make_authorblock();
        new5.write(reinterpret_cast<char*>(&authorblock), sizeof(authorblock));
        std::fstream new6(Author_path_, std::ios::in | std::ios::out | std::ios::binary | std::ios::trunc);

        std::fstream new7(Keyword_file_path_, std::ios::in | std::ios::out | std::ios::binary | std::ios::trunc);
        Keyword_Head = make_header();
        new7.write(reinterpret_cast<char*>(&Keyword_Head), sizeof(Header));
        KeywordBlock keywordblock = make_keywordblock();
        new7.write(reinterpret_cast<char*>(&keywordblock), sizeof(keywordblock));
        std::fstream new8(Keyword_path_, std::ios::in | std::ios::out | std::ios::binary | std::ios::trunc);
    }
    Book_file_.open(Book_path_, std::ios::in | std::ios::out | std::ios::binary);
    ISBN_index_.open(ISBN_path_, std::ios::in | std::ios::out | std::ios::binary);
    Bookname_file_.open(Bookname_file_path_, std::ios::in | std::ios::out | std::ios::binary);
    Bookname_index_.open(Bookname_path_, std::ios::in | std::ios::out | std::ios::binary);
    Author_file_.open(Author_file_path_, std::ios::in | std::ios::out | std::ios::binary);
    Author_index_.open(Author_path_, std::ios::in | std::ios::out | std::ios::binary);
    Keyword_file_.open(Keyword_file_path_, std::ios::in | std::ios::out | std::ios::binary);
    Keyword_index_.open(Keyword_path_, std::ios::in | std::ios::out | std::ios::binary);
}


//所有用于比较的辅助函数
int isbn_cmp(const Book &a, const Book &b) {
    int len = std::min(a.ISBN_len, b.ISBN_len);
    int p = memcmp(a.ISBN, b.ISBN, len);
    if (p < 0)return -1;
    if (p > 0)return 1;
    if (a.ISBN_len > b.ISBN_len)return 1;
    if (a.ISBN_len < b.ISBN_len)return -1;
    return 0;
}
int bookname_cmp(const Bookname_record &a, const Bookname_record &b) {
    int len = std::min(a.len, b.len);
    int p = memcmp(a.Bookname, b.Bookname, len);
    if (p < 0)return -1;
    if (p > 0)return 1;
    if (a.len > b.len)return 1;
    if (a.len < b.len)return -1;
    int length = std::min(a.ISBN_len, b.ISBN_len);
    int q = memcmp(a.ISBN, b.ISBN, length);
    if (q < 0)return -1;
    if (q > 0)return 1;
    if (a.ISBN_len > b.ISBN_len)return 1;
    if (a.ISBN_len < b.ISBN_len)return -1;
    return 0;
}
int author_cmp(const Author_record &a, const Author_record &b) {
    int len = std::min(a.len, b.len);
    int p = memcmp(a.Author, b.Author, len);
    if (p < 0)return -1;
    if (p > 0)return 1;
    if (a.len > b.len)return 1;
    if (a.len < b.len)return -1;
    int length = std::min(a.ISBN_len, b.ISBN_len);
    int q = memcmp(a.ISBN, b.ISBN, length);
    if (q < 0)return -1;
    if (q > 0)return 1;
    if (a.ISBN_len > b.ISBN_len)return 1;
    if (a.ISBN_len < b.ISBN_len)return -1;
    return 0;
}
int keyword_cmp(const Keyword_record &a, const Keyword_record &b) {
    int len = std::min(a.len, b.len);
    int p = memcmp(a.keyword, b.keyword, len);
    if (p < 0)return -1;
    if (p > 0)return 1;
    if (a.len > b.len)return 1;
    if (a.len < b.len)return -1;
    int length = std::min(a.ISBN_len, b.ISBN_len);
    int q = memcmp(a.ISBN, b.ISBN, length);
    if (q < 0)return -1;
    if (q > 0)return 1;
    if (a.ISBN_len > b.ISBN_len)return 1;
    if (a.ISBN_len < b.ISBN_len)return -1;
    return 0;
}


//所有索引的二分查找
int BookData::isbn_locate(const Book &book,int n) {
    int l = 0, r = n;
    while (l < r) {
        int mid = (l + r) / 2;
        ISBN_index tmp = read_isbn_index(mid);
        if (isbn_cmp(tmp.min_ISBN,book) <= 0) {
            l = mid + 1;
        }else {
            r = mid;
        }
    }
    return l - 1;
};
int BookData::bookname_locate(const Bookname_record &book,int n) {
    int l = 0, r = n;
    while (l < r) {
        int mid = (l + r) / 2;
        Bookname_index tmp = read_bookname_index(mid);
        if (bookname_cmp(tmp.min_BOOKNAME,book) <= 0) {
            l = mid + 1;
        }else {
            r = mid;
        }
    }
    return l - 1;
};
int BookData::author_locate(const Author_record &book,int n) {
    int l = 0, r = n;
    while (l < r) {
        int mid = (l + r) / 2;
        Author_index tmp = read_author_index(mid);
        if (author_cmp(tmp.min_AUTHOR,book) <= 0) {
            l = mid + 1;
        }else {
            r = mid;
        }
    }
    return l - 1;
};
int BookData::keyword_locate(const Keyword_record &record,int n) {
    int l = 0, r = n;
    while (l < r) {
        int mid = (l + r) / 2;
        Keyword_index tmp = read_keyword_index(mid);
        if (keyword_cmp(tmp.min_KEYWORD,record) <= 0) {
            l = mid + 1;
        }else {
            r = mid;
        }
    }
    return l - 1;
};



//四个块状链表相关的操作
void BookData::isbn_index_add(ll tag, ISBN_index isbn) {
    for (int i = Book_Head.real_size; i > tag; i--) {
        ISBN_index tmp = read_isbn_index(i - 1);
        write_isbn_index(i,tmp);
    }
    Book_Head.real_size++;
    write_isbn_index(tag,isbn);
}
void BookData::isbn_index_erase(ll tag) {
    for (int i = tag + 1; i < Book_Head.real_size; i++) {
        ISBN_index tmp = read_isbn_index(i);
        write_isbn_index(i - 1,tmp);
    }
    Book_Head.real_size--;
}
void BookData::BookRelease(ll tag, BookBlock& block) {
    ll next = Book_Head.head_free_num;
    block = make_bookblock();
    block.next = next;
    write_book(tag,block);
    Book_Head.head_free_num = tag;
}
int BookData::BookBlock_alloc(BookBlock& block) {
    int tag;
    if (Book_Head.head_free_num == -1) {
        tag = Book_Head.size;
        Book_Head.size++;
    }else {
        tag = Book_Head.head_free_num;
        ll next;
        read_ready(Book_file_,book_pose(tag));
        Book_file_.read(reinterpret_cast<char*>(&next),sizeof(next));
        Book_Head.head_free_num = next;
    }
    write_book(tag,block);
    return tag;
}
void BookData::BookBlock_split(ll tag, ll index_pose, BookBlock& block) {
    int p = block.size;
    int newsize = p / 2;
    BookBlock newblock = make_bookblock();
    newblock.next = block.next;
    newblock.size = newsize;
    for (int i = 0; i < newsize; i++) {
        newblock.map[i] = block.map[i + p - newsize];
    }
    block.size = p - newsize;
    block.next = BookBlock_alloc(newblock);
    std::memset(&block.map[block.size],0,(p - block.size) * sizeof(Book));
    write_book(tag,block);
    write_book(block.next,newblock);
    ISBN_index nextindex{};
    nextindex.min_ISBN = newblock.map[0];
    nextindex.id = block.next;
    isbn_index_add(index_pose + 1,nextindex);
}
void BookData::BookBlock_merge(ll tag, ll index_pose, BookBlock& block) {
    while (block.size <= capacity / 2 && block.next != -1) {
        BookBlock nextblock = read_book(block.next);
        ll next = block.next;
        if (block.size + nextblock.size >= capacity) break;
        for (int i = 0; i < nextblock.size; i++) {
            block.map[i + block.size] = nextblock.map[i];
        }
        block.next = nextblock.next;
        block.size += nextblock.size;
        write_book(tag,block);
        BookRelease(next, nextblock);
        isbn_index_erase(index_pose + 1);
    }
}
void BookData::insert(Book book) {
    if (Book_Head.real_size == 0) {
        int tag = Book_Head.head_num;
        BookBlock block = make_bookblock();
        if (tag < 0) {
            tag = BookBlock_alloc(block);
            Book_Head.head_num = tag;
        }
        block.next = -1;
        block.size = 1;
        block.map[0] = book;
        write_book(tag,block);
        ISBN_index dir;
        dir.min_ISBN = book;
        dir.id = tag;
        isbn_index_add(0,dir);
        return;
    }
    int tar = isbn_locate(book,Book_Head.real_size);
    if (tar < 0) tar = 0;
    ISBN_index dir = read_isbn_index(tar);
    int target = dir.id;
    BookBlock block = read_book(target);
    int pose = block.size;
    for (int i = 0; i < block.size; ++i) {
        if (isbn_cmp(block.map[i],book) >= 0) {
            pose = i;
            break;
        }
    }
    block.size++;
    for (int i = block.size - 1; i > pose; --i) {
        block.map[i] = block.map[i - 1];
    }
    block.map[pose] = book;
    if (block.size > capacity) {
        BookBlock_split(target, tar, block);
    }else {
        write_book(target,block);
    }
    if (pose == 0) {
        dir.min_ISBN = book;
        write_isbn_index(tar,dir);
    }
}
void BookData::erase(Book book) {
    int tar = isbn_locate(book,Book_Head.real_size);
    if (tar < 0) return;
    ISBN_index dir = read_isbn_index(tar);
    int target = dir.id;
    BookBlock block = read_book(target);
    int pose = -1;
    for (int i = 0; i < block.size; ++i) {
        if (isbn_cmp(block.map[i],book) == 0) {
            pose = i;
        }
    }
    if (pose == -1) return;
    block.size--;
    for (int i = pose; i < block.size; ++i) {
        block.map[i] = block.map[i + 1];
    }
    if (block.size == 0) {
        int next = block.next;
        if (tar == 0) {
            Book_Head.head_num = next;
        }else {
            ISBN_index before = read_isbn_index(tar - 1);
            int before_tag = before.id;
            BookBlock before_block = read_book(before_tag);
            before_block.next = next;
            write_book(before_tag,before_block);
        }
        BookRelease(target, block);
        isbn_index_erase(tar);
        return;
    }
    write_book(target,block);
    if (pose == 0) {
        dir.min_ISBN = block.map[0];
        write_isbn_index(tar,dir);
    }
    if (block.size < capacity / 2) {
        BookBlock_merge(target,tar,block);
    }
}
ll BookData::findbook(Book book) {
    if (Book_Head.real_size == 0) {
        return -1;
    }
    int tar = isbn_locate(book,Book_Head.real_size);
    if (tar < 0) tar = 0;
    ISBN_index dir = read_isbn_index(tar);
    int progress = dir.id;
    while (progress != -1) {
        BookBlock block = read_book(progress);
        for (int i = 0; i < block.size; ++i) {
            if (isbn_cmp(block.map[i],book) == 0) {
                return book_pose(progress) + sizeof(ll) + i * sizeof(book);
            }
        }
        progress = block.next;
    }
    return -1;
}


void BookData::bookname_index_add(ll tag, Bookname_index isbn) {
    for (int i = Bookname_Head.real_size; i > tag; i--) {
        Bookname_index tmp = read_bookname_index(i - 1);
        write_bookname_index(i,tmp);
    }
    Bookname_Head.real_size++;
    write_bookname_index(tag,isbn);
}
void BookData::bookname_index_erase(ll tag) {
    for (int i = tag + 1; i < Bookname_Head.real_size; i++) {
        Bookname_index tmp = read_bookname_index(i);
        write_bookname_index(i - 1,tmp);
    }
    Bookname_Head.real_size--;
}
void BookData::BooknameRelease(ll tag, BooknameBlock& block) {
    ll next = Bookname_Head.head_free_num;
    block = make_booknameblock();
    block.next = next;
    write_bookname(tag,block);
    Bookname_Head.head_free_num = tag;
}
int BookData::BooknameBlock_alloc(BooknameBlock& block) {
    int tag;
    if (Bookname_Head.head_free_num == -1) {
        tag = Bookname_Head.size;
        Bookname_Head.size++;
    }else {
        tag = Bookname_Head.head_free_num;
        ll next;
        read_ready(Bookname_file_,bookname_pose(tag));
        Bookname_file_.read(reinterpret_cast<char*>(&next),sizeof(next));
        Bookname_Head.head_free_num = next;
    }
    write_bookname(tag,block);
    return tag;
}
void BookData::BooknameBlock_split(ll tag, ll index_pose, BooknameBlock& block) {
    int p = block.size;
    int newsize = p / 2;
    BooknameBlock newblock = make_booknameblock();
    newblock.next = block.next;
    newblock.size = newsize;
    for (int i = 0; i < newsize; i++) {
        newblock.map[i] = block.map[i + p - newsize];
    }
    block.size = p - newsize;
    block.next = BooknameBlock_alloc(newblock);
    std::memset(&block.map[block.size],0,(p - block.size) * sizeof(Bookname_record));
    write_bookname(tag,block);
    write_bookname(block.next,newblock);
    Bookname_index nextindex{};
    nextindex.min_BOOKNAME = newblock.map[0];
    nextindex.id = block.next;
    bookname_index_add(index_pose + 1,nextindex);
}
void BookData::BooknameBlock_merge(ll tag, ll index_pose, BooknameBlock& block) {
    while (block.size <= capacity / 2 && block.next != -1) {
        BooknameBlock nextblock = read_bookname(block.next);
        ll next = block.next;
        if (block.size + nextblock.size >= capacity) break;
        for (int i = 0; i < nextblock.size; i++) {
            block.map[i + block.size] = nextblock.map[i];
        }
        block.next = nextblock.next;
        block.size += nextblock.size;
        write_bookname(tag,block);
        BooknameRelease(next, nextblock);
        bookname_index_erase(index_pose + 1);
    }
}
void BookData::bookname_insert(std::string bookname, std::string isbn) {
    Bookname_record entry = make_bookname_record(bookname, isbn);
    if (Bookname_Head.real_size == 0) {
        int tag = Bookname_Head.head_num;
        BooknameBlock block = make_booknameblock();
        if (tag < 0) {
            tag = BooknameBlock_alloc(block);
            Bookname_Head.head_num = tag;
        }
        block.next = -1;
        block.size = 1;
        block.map[0] = entry;
        write_bookname(tag,block);
        Bookname_index dir{};
        dir.min_BOOKNAME = entry;
        dir.id = tag;
        bookname_index_add(0,dir);
        return;
    }
    int tar = bookname_locate(entry,Bookname_Head.real_size);
    if (tar < 0) tar = 0;
    Bookname_index dir = read_bookname_index(tar);
    int target = dir.id;
    BooknameBlock block = read_bookname(target);
    int pose = block.size;
    for (int i = 0; i < block.size; ++i) {
        if (bookname_cmp(block.map[i],entry) >= 0) {
            pose = i;
            break;
        }
    }
    block.size++;
    for (int i = block.size - 1; i > pose; --i) {
        block.map[i] = block.map[i - 1];
    }
    block.map[pose] = entry;
    if (block.size > capacity) {
        BooknameBlock_split(target, tar, block);
    }else {
        write_bookname(target,block);
    }
    if (pose == 0) {
        dir.min_BOOKNAME = entry;
        write_bookname_index(tar,dir);
    }
}
void BookData::bookname_erase(std::string bookname, std::string isbn) {
    Bookname_record entry = make_bookname_record(bookname, isbn);
    int tar = bookname_locate(entry,Bookname_Head.real_size);
    if (tar < 0) return;
    Bookname_index dir = read_bookname_index(tar);
    int target = dir.id;
    BooknameBlock block = read_bookname(target);
    int pose = -1;
    for (int i = 0; i < block.size; ++i) {
        if (bookname_cmp(block.map[i],entry) == 0) {
            pose = i;
        }
    }
    if (pose == -1) return;
    block.size--;
    for (int i = pose; i < block.size; ++i) {
        block.map[i] = block.map[i + 1];
    }
    if (block.size == 0) {
        int next = block.next;
        if (tar == 0) {
            Bookname_Head.head_num = next;
        }else {
            Bookname_index before = read_bookname_index(tar - 1);
            int before_tag = before.id;
            BooknameBlock before_block = read_bookname(before_tag);
            before_block.next = next;
            write_bookname(before_tag,before_block);
        }
        BooknameRelease(target, block);
        bookname_index_erase(tar);
        return;
    }
    write_bookname(target,block);
    if (pose == 0) {
        dir.min_BOOKNAME = block.map[0];
        write_bookname_index(tar,dir);
    }
    if (block.size < capacity / 2) {
        BooknameBlock_merge(target,tar,block);
    }
};
int string_cmp_bookname(Bookname_record& a, std::string& b) {
    int length = std::min(a.len, (int)b.size());
    int p = memcmp(a.Bookname, b.c_str(), length);
    if (p < 0) return -1;
    if (p > 0) return 1;
    if (a.len < b.size()) return -1;
    if (a.len > b.size()) return 1;
    return 0;
}
std::vector<Bookname_record> BookData::bookname_find(std::string bookname) {
    if (Bookname_Head.real_size == 0) {
        return {};
    }
    std::vector<Bookname_record> ans;
    Bookname_record entry = make_bookname_record(bookname, "");
    int tar = bookname_locate(entry,Bookname_Head.real_size);
    if (tar < 0) tar = 0;
    Bookname_index dir = read_bookname_index(tar);
    int progress = dir.id;
    while (progress != -1) {
        bool end = false;
        BooknameBlock block = read_bookname(progress);
        for (int i = 0; i < block.size; ++i) {
            if (string_cmp_bookname(block.map[i],bookname) > 0) {
                end = true;
                break;
            }
            if (string_cmp_bookname(block.map[i],bookname) == 0) {
                ans.push_back(block.map[i]);
            }
        }
        if (end)break;
        progress = block.next;
    }
    return ans;
}


void BookData::author_index_add(ll tag, Author_index isbn) {
    for (int i = Author_Head.real_size; i > tag; i--) {
        Author_index tmp = read_author_index(i - 1);
        write_author_index(i,tmp);
    }
    Author_Head.real_size++;
    write_author_index(tag,isbn);
}
void BookData::author_index_erase(ll tag) {
    for (int i = tag + 1; i < Author_Head.real_size; i++) {
        Author_index tmp = read_author_index(i);
        write_author_index(i - 1,tmp);
    }
    Author_Head.real_size--;
}
void BookData::AuthorRelease(ll tag, AuthorBlock& block) {
    ll next = Author_Head.head_free_num;
    block = make_authorblock();
    block.next = next;
    write_author(tag,block);
    Author_Head.head_free_num = tag;
}
int BookData::AuthorBlock_alloc(AuthorBlock& block) {
    int tag;
    if (Author_Head.head_free_num == -1) {
        tag = Author_Head.size;
        Author_Head.size++;
    }else {
        tag = Author_Head.head_free_num;
        ll next;
        read_ready(Author_file_,author_pose(tag));
        Author_file_.read(reinterpret_cast<char*>(&next),sizeof(next));
        Author_Head.head_free_num = next;
    }
    write_author(tag,block);
    return tag;
}
void BookData::AuthorBlock_split(ll tag, ll index_pose, AuthorBlock& block) {
    int p = block.size;
    int newsize = p / 2;
    AuthorBlock newblock = make_authorblock();
    newblock.next = block.next;
    newblock.size = newsize;
    for (int i = 0; i < newsize; i++) {
        newblock.map[i] = block.map[i + p - newsize];
    }
    block.size = p - newsize;
    block.next = AuthorBlock_alloc(newblock);
    std::memset(&block.map[block.size],0,(p - block.size) * sizeof(Author_record));
    write_author(tag,block);
    write_author(block.next,newblock);
    Author_index nextindex{};
    nextindex.min_AUTHOR = newblock.map[0];
    nextindex.id = block.next;
    author_index_add(index_pose + 1,nextindex);
}
void BookData::AuthorBlock_merge(ll tag, ll index_pose, AuthorBlock& block) {
    while (block.size <= capacity / 2 && block.next != -1) {
        AuthorBlock nextblock = read_author(block.next);
        ll next = block.next;
        if (block.size + nextblock.size >= capacity) break;
        for (int i = 0; i < nextblock.size; i++) {
            block.map[i + block.size] = nextblock.map[i];
        }
        block.next = nextblock.next;
        block.size += nextblock.size;
        write_author(tag,block);
        AuthorRelease(next, nextblock);
        author_index_erase(index_pose + 1);
    }
}
void BookData::author_insert(std::string author, std::string isbn) {
    Author_record entry = make_author_record(author, isbn);
    if (Author_Head.real_size == 0) {
        int tag = Author_Head.head_num;
        AuthorBlock block = make_authorblock();
        if (tag < 0) {
            tag = AuthorBlock_alloc(block);
            Author_Head.head_num = tag;
        }
        block.next = -1;
        block.size = 1;
        block.map[0] = entry;
        write_author(tag, block);
        Author_index dir{};
        dir.min_AUTHOR = entry;
        dir.id = tag;
        author_index_add(0, dir);
        return;
    }
    int tar = author_locate(entry, Author_Head.real_size);
    if (tar < 0) tar = 0;
    Author_index dir = read_author_index(tar);
    int target = dir.id;
    AuthorBlock block = read_author(target);
    int pose = block.size;
    for (int i = 0; i < block.size; ++i) {
        if (author_cmp(block.map[i], entry) >= 0) {
            pose = i;
            break;
        }
    }
    block.size++;
    for (int i = block.size - 1; i > pose; --i) {
        block.map[i] = block.map[i - 1];
    }
    block.map[pose] = entry;
    if (block.size > capacity) {
        AuthorBlock_split(target, tar, block);
    } else {
        write_author(target, block);
    }
    if (pose == 0) {
        dir.min_AUTHOR = entry;
        write_author_index(tar, dir);
    }
}
void BookData::author_erase(std::string author, std::string isbn) {
    Author_record entry = make_author_record(author, isbn);
    int tar = author_locate(entry, Author_Head.real_size);
    if (tar < 0) return;
    Author_index dir = read_author_index(tar);
    int target = dir.id;
    AuthorBlock block = read_author(target);
    int pose = -1;
    for (int i = 0; i < block.size; ++i) {
        if (author_cmp(block.map[i], entry) == 0) {
            pose = i;
        }
    }
    if (pose == -1) return;
    block.size--;
    for (int i = pose; i < block.size; ++i) {
        block.map[i] = block.map[i + 1];
    }
    if (block.size == 0) {
        int next = block.next;
        if (tar == 0) {
            Author_Head.head_num = next;
        } else {
            Author_index before = read_author_index(tar - 1);
            int before_tag = before.id;
            AuthorBlock before_block = read_author(before_tag);
            before_block.next = next;
            write_author(before_tag, before_block);
        }
        AuthorRelease(target, block);
        author_index_erase(tar);
        return;
    }
    write_author(target, block);
    if (pose == 0) {
        dir.min_AUTHOR = block.map[0];
        write_author_index(tar, dir);
    }
    if (block.size < capacity / 2) {
        AuthorBlock_merge(target, tar, block);
    }
}
int string_cmp_author(Author_record& a, std::string& b) {
    int length = std::min(a.len, (int)b.size());
    int p = memcmp(a.Author, b.c_str(), length);
    if (p < 0) return -1;
    if (p > 0) return 1;
    if (a.len < b.size()) return -1;
    if (a.len > b.size()) return 1;
    return 0;
}
std::vector<Author_record> BookData::author_find(std::string author) {
    if (Author_Head.real_size == 0) {
        return {};
    }
    std::vector<Author_record> ans;
    Author_record entry = make_author_record(author, "");
    int tar = author_locate(entry, Author_Head.real_size);
    if (tar < 0) tar = 0;
    Author_index dir = read_author_index(tar);
    int progress = dir.id;
    while (progress != -1) {
        bool end = false;
        AuthorBlock block = read_author(progress);
        for (int i = 0; i < block.size; ++i) {
            if (string_cmp_author(block.map[i], author) > 0) {
                end = true;
                break;
            }
            if (string_cmp_author(block.map[i], author) == 0) {
                ans.push_back(block.map[i]);
            }
        }
        if (end) break;
        progress = block.next;
    }
    return ans;
}


void BookData::keyword_index_add(ll tag, Keyword_index isbn) {
    for (int i = Keyword_Head.real_size; i > tag; i--) {
        Keyword_index tmp = read_keyword_index(i - 1);
        write_keyword_index(i,tmp);
    }
    Keyword_Head.real_size++;
    write_keyword_index(tag,isbn);
}
void BookData::keyword_index_erase(ll tag) {
    for (int i = tag + 1; i < Keyword_Head.real_size; i++) {
        Keyword_index tmp = read_keyword_index(i);
        write_keyword_index(i - 1,tmp);
    }
    Keyword_Head.real_size--;
}
void BookData::KeywordRelease(ll tag, KeywordBlock& block) {
    ll next = Keyword_Head.head_free_num;
    block = make_keywordblock();
    block.next = next;
    write_keyword(tag,block);
    Keyword_Head.head_free_num = tag;
}
int BookData::KeywordBlock_alloc(KeywordBlock& block) {
    int tag;
    if (Keyword_Head.head_free_num == -1) {
        tag = Keyword_Head.size;
        Keyword_Head.size++;
    }else {
        tag = Keyword_Head.head_free_num;
        ll next;
        read_ready(Keyword_file_,keyword_pose(tag));
        Keyword_file_.read(reinterpret_cast<char*>(&next),sizeof(next));
        Keyword_Head.head_free_num = next;
    }
    write_keyword(tag,block);
    return tag;
}
void BookData::KeywordBlock_split(ll tag, ll index_pose, KeywordBlock& block) {
    int p = block.size;
    int newsize = p / 2;
    KeywordBlock newblock = make_keywordblock();
    newblock.next = block.next;
    newblock.size = newsize;
    for (int i = 0; i < newsize; i++) {
        newblock.map[i] = block.map[i + p - newsize];
    }
    block.size = p - newsize;
    block.next = KeywordBlock_alloc(newblock);
    std::memset(&block.map[block.size],0,(p - block.size) * sizeof(Keyword_record));
    write_keyword(tag,block);
    write_keyword(block.next,newblock);
    Keyword_index nextindex{};
    nextindex.min_KEYWORD = newblock.map[0];
    nextindex.id = block.next;
    keyword_index_add(index_pose + 1,nextindex);
}
void BookData::KeywordBlock_merge(ll tag, ll index_pose, KeywordBlock& block) {
    while (block.size <= capacity / 2 && block.next != -1) {
        KeywordBlock nextblock = read_keyword(block.next);
        ll next = block.next;
        if (block.size + nextblock.size >= capacity) break;
        for (int i = 0; i < nextblock.size; i++) {
            block.map[i + block.size] = nextblock.map[i];
        }
        block.next = nextblock.next;
        block.size += nextblock.size;
        write_keyword(tag,block);
        KeywordRelease(next, nextblock);
        keyword_index_erase(index_pose + 1);
    }
}
void BookData::keyword_insert(std::string keyword, std::string isbn) {
    Keyword_record entry = make_keyword_record(keyword, isbn);
    if (Keyword_Head.real_size == 0) {
        int tag = Keyword_Head.head_num;
        KeywordBlock block = make_keywordblock();
        if (tag < 0) {
            tag = KeywordBlock_alloc(block);
            Keyword_Head.head_num = tag;
        }
        block.next = -1;
        block.size = 1;
        block.map[0] = entry;
        write_keyword(tag, block);
        Keyword_index dir{};
        dir.min_KEYWORD = entry;
        dir.id = tag;
        keyword_index_add(0, dir);
        return;
    }
    int tar = keyword_locate(entry, Keyword_Head.real_size);
    if (tar < 0) tar = 0;
    Keyword_index dir = read_keyword_index(tar);
    int target = dir.id;
    KeywordBlock block = read_keyword(target);
    int pose = block.size;
    for (int i = 0; i < block.size; ++i) {
        if (keyword_cmp(block.map[i], entry) >= 0) {
            pose = i;
            break;
        }
    }
    block.size++;
    for (int i = block.size - 1; i > pose; --i) {
        block.map[i] = block.map[i - 1];
    }
    block.map[pose] = entry;
    if (block.size > capacity) {
        KeywordBlock_split(target, tar, block);
    } else {
        write_keyword(target, block);
    }
    if (pose == 0) {
        dir.min_KEYWORD = entry;
        write_keyword_index(tar, dir);
    }
}
void BookData::keyword_erase(std::string keyword, std::string isbn) {
    Keyword_record entry = make_keyword_record(keyword, isbn);
    int tar = keyword_locate(entry, Keyword_Head.real_size);
    if (tar < 0) return;
    Keyword_index dir = read_keyword_index(tar);
    int target = dir.id;
    KeywordBlock block = read_keyword(target);
    int pose = -1;
    for (int i = 0; i < block.size; ++i) {
        if (keyword_cmp(block.map[i], entry) == 0) {
            pose = i;
        }
    }
    if (pose == -1) return;
    block.size--;
    for (int i = pose; i < block.size; ++i) {
        block.map[i] = block.map[i + 1];
    }
    if (block.size == 0) {
        int next = block.next;
        if (tar == 0) {
            Keyword_Head.head_num = next;
        } else {
            Keyword_index before = read_keyword_index(tar - 1);
            int before_tag = before.id;
            KeywordBlock before_block = read_keyword(before_tag);
            before_block.next = next;
            write_keyword(before_tag, before_block);
        }
        KeywordRelease(target, block);
        keyword_index_erase(tar);
        return;
    }
    write_keyword(target, block);
    if (pose == 0) {
        dir.min_KEYWORD = block.map[0];
        write_keyword_index(tar, dir);
    }
    if (block.size < capacity / 2) {
        KeywordBlock_merge(target, tar, block);
    }
}
int string_cmp_keyword(Keyword_record& a, std::string& b) {
    int length = std::min(a.len, (int)b.size());
    int p = memcmp(a.keyword, b.c_str(), length);
    if (p < 0) return -1;
    if (p > 0) return 1;
    if (a.len < b.size()) return -1;
    if (a.len > b.size()) return 1;
    return 0;
}
std::vector<Keyword_record> BookData::keyword_find(std::string keyword) {
    if (Keyword_Head.real_size == 0) {
        return {};
    }
    std::vector<Keyword_record> ans;
    Keyword_record entry = make_keyword_record(keyword, "");
    int tar = keyword_locate(entry, Keyword_Head.real_size);
    if (tar < 0) tar = 0;
    Keyword_index dir = read_keyword_index(tar);
    int progress = dir.id;
    while (progress != -1) {
        bool end = false;
        KeywordBlock block = read_keyword(progress);
        for (int i = 0; i < block.size; ++i) {
            if (string_cmp_keyword(block.map[i], keyword) > 0) {
                end = true;
                break;
            }
            if (string_cmp_keyword(block.map[i], keyword) == 0) {
                ans.push_back(block.map[i]);
            }
        }
        if (end) break;
        progress = block.next;
    }
    return ans;
}

//图书状态更新函数
void BookData::purchase(std::string isbn, int quantity) {
    Book book = make_book(isbn);
    ll pose = findbook(book);
    Book_file_.seekg(pose);
    Book_file_.read(reinterpret_cast<char*>(&book), sizeof(Book));
    book.stock -= quantity;
    Book_file_.seekp(pose);
    Book_file_.write(reinterpret_cast<char*>(&book), sizeof(Book));
}
void BookData::update(Book& book, Book& newbook) {
    std::string oldBookname(book.Bookname, book.Bookname_len);
    std::string newBookname(newbook.Bookname, newbook.Bookname_len);
    std::string oldAuthor(book.Author, book.Author_len);
    std::string newAuthor(newbook.Author, newbook.Author_len);
    std::string oldISBN(book.ISBN, book.ISBN_len);
    std::string newISBN(newbook.ISBN, newbook.ISBN_len);
    std::string oldKeyword(book.keyword, book.keyword_len);
    std::string newKeyword(newbook.keyword, newbook.keyword_len);
    erase(book);
    insert(newbook);
    if (oldISBN != newISBN || oldBookname != newBookname) {
        if (!oldBookname.empty()) {
            bookname_erase(oldBookname, oldISBN);
        }
        if (!newBookname.empty()) {
            bookname_insert(newBookname, newISBN);
        }
    }

    if (oldISBN != newISBN || oldAuthor != newAuthor) {
        if (!oldAuthor.empty()) {
            author_erase(oldAuthor, oldISBN);
        }
        if (!newAuthor.empty()) {
            author_insert(newAuthor, newISBN);
        }
    }

    if (oldISBN != newISBN || oldKeyword != newKeyword) {
        if (!oldKeyword.empty()) {
            std::vector<Keyword_record> oldKeywords = keyword_analyze(book);
            for (auto p : oldKeywords) {
                keyword_erase(std::string(p.keyword, p.len),std::string(p.ISBN, p.ISBN_len));
            }
        }
        if (!newKeyword.empty()) {
            std::vector<Keyword_record> newKeywords = keyword_analyze(newbook);
            for (auto p : newKeywords) {
                keyword_insert(std::string(p.keyword, p.len),std::string(p.ISBN, p.ISBN_len));
            }
        }
    }
};

//搜索函数
Book BookData::search(std::string isbn) {
    Book book = make_book(isbn);
    ll pose = findbook(book);
    if (pose != -1) {
        Book_file_.seekg(pose);
        Book_file_.read(reinterpret_cast<char*>(&book), sizeof(Book));
        return book;
    }
    return Book{};
};
std::vector<Book> BookData::bookname_search(std::string bookname) {
    std::vector<Bookname_record> ans = bookname_find(bookname);
    std::vector<Book> result;
    for (auto p : ans) {
        result.push_back(search(std::string(p.ISBN, p.ISBN_len)));
    }
    return result;
};
std::vector<Book> BookData::author_search(std::string author) {
    std::vector<Author_record> ans = author_find(author);
    std::vector<Book> result;
    for (auto p : ans) {
        result.push_back(search(std::string(p.ISBN, p.ISBN_len)));
    }
    return result;
};
std::vector<Book> BookData::keyword_search(std::string keyword) {
    std::vector<Keyword_record> ans = keyword_find(keyword);
    std::vector<Book> result;
    for (auto p : ans) {
        result.push_back(search(std::string(p.ISBN, p.ISBN_len)));
    }
    return result;
};

std::vector<Book> BookData::get_all() {
    std::vector<Book> result;
    for (int i = 0 ; i < Book_Head.real_size; i++) {
        ISBN_index p = read_isbn_index(i);
        BookBlock block = read_book(p.id);
        for (int i = 0; i < block.size; i++) {
            result.push_back(block.map[i]);
        }
    }
    return result;
};
