#ifndef BOOKSTORE_ACCOUNTDATA_H
#define BOOKSTORE_ACCOUNTDATA_H
#include <iostream>
#include <fstream>
#include <string>
using ll = long long;
const int Capacity = 64;
struct Account {
    char userid[30];
    char password[30];
    char username[30];
    int privilege;
    int password_len;
    int userid_len;
    int username_len;
};
struct dirEntry {
    Account min_account;
    ll id;
};
struct Block {
    ll next;
    Account map[Capacity + 3];
    ll size;
};
struct Headerr {
    int size;
    int real_size;
    int head_num;
    int head_free_num;
};

class AccountData {
private:
    std::fstream Account_file_;
    std::fstream dir_file_;
    std::string Account_path_;
    std::string dir_path_;
    Headerr Head;
    void read_ready(std::fstream& f, ll x);
    void write_ready(std::fstream& f, ll x);

    Block read_account(ll x);
    void write_account(ll x, Block& block);
    dirEntry read_dir(ll x);
    void write_dir(ll x, dirEntry& entry);
    int locate(const Account& account, int n);
    void dir_add(ll tag, dirEntry& entry);
    void dir_erase(ll tag);
    void release(ll tag, Block& block);
    int block_alloc(Block& block);
    void block_split(ll tag, ll index_pose, Block& block);
    void block_merge(ll tag, ll index_pose, Block& block);
    void open_init();

public:
    AccountData(const std::string& data_path, const std::string& dir_path);
    ~AccountData();

    void insert(const Account& account);
    void erase(const Account& account);
    ll find(std::string userid, Account& account);


    void init();
    bool exists(std::string userid);
    int getAuthority(std::string userid);
    bool checkPassword(std::string userid, std::string password);
    bool addAccount(std::string userid,std::string password, int privilege, std::string username);
    bool deleteAccount(std::string userid);
    bool changePassword(std::string userid, std::string newPassword);
};




#endif //BOOKSTORE_ACCOUNTDATA_H
