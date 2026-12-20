#include "AccountData.h"
#include <iostream>
#include <cstring>
Account make_account(std::string userid, std::string password = "", std::string username = "", int privilege = 1) {
    Account account{};
    account.userid_len = userid.size();
    memcpy(account.userid, userid.c_str(), userid.size());
    account.password_len = password.size();
    memcpy(account.password, password.c_str(), password.size());
    account.username_len = username.size();
    memcpy(account.username, username.c_str(), username.size());
    account.privilege= privilege;
    return account;
}
Headerr make_headerr() {
    Headerr head{};
    head.size = 1;
    head.real_size = 0;
    head.head_num = 0;
    head.head_free_num = -1;
    return head;
}
int account_cmp(const Account& a, const Account& b) {
    int length = std::min(a.userid_len, b.userid_len);
    int p = memcmp(a.userid, b.userid, length);
    if (p < 0) return -1;
    if (p > 0) return 1;
    if (a.userid_len < b.userid_len) return -1;
    if (a.userid_len > b.userid_len) return 1;
    return 0;
}
int string_cmp(const Account& a, const std::string& b) {
    int length = std::min(a.userid_len, (int)b.size());
    int p = memcmp(a.userid, b.c_str(), length);
    if (p < 0) return -1;
    if (p > 0) return 1;
    if (a.userid_len < b.size()) return -1;
    if (a.userid_len > b.size()) return 1;
    return 0;
}
Block make_block() {
    Block block;
    memset(&block,0,sizeof(block));
    block.next = -1;
    return block;
}
ll account_pose(int x) {
    return sizeof(Headerr) + x * sizeof(Block);
}
ll dir_pose(int x) {
    return x * sizeof(dirEntry);
}
AccountData::AccountData(const std::string& data_path, const std::string& dir_path) {
    Account_path_ = data_path;
    dir_path_ = dir_path;
    open_init();
    Account_file_.seekg(0);
    Account_file_.read(reinterpret_cast<char*>(&Head), sizeof(Headerr));
}
AccountData::~AccountData() {
    Account_file_.seekp(0);
    Account_file_.write(reinterpret_cast<char*>(&Head), sizeof(Headerr));
    Account_file_.close();
    dir_file_.close();
}
void AccountData::read_ready(std::fstream& f, ll x) {
    f.clear();
    f.seekg(x);
}

void AccountData::write_ready(std::fstream& f, ll x) {
    f.clear();
    f.seekp(x);
}

Block AccountData::read_account(ll x) {
    Block block{};
    read_ready(Account_file_, account_pose(x));
    Account_file_.read(reinterpret_cast<char*>(&block), sizeof(block));
    return block;
}

void AccountData::write_account(ll x, Block& block) {
    write_ready(Account_file_, account_pose(x));
    Account_file_.write(reinterpret_cast<char*>(&block), sizeof(block));
}
dirEntry AccountData::read_dir(ll x) {
    dirEntry entry{};
    read_ready(dir_file_, dir_pose(x));
    dir_file_.read(reinterpret_cast<char*>(&entry), sizeof(entry));
    return entry;
}

void AccountData::write_dir(ll x, dirEntry& entry) {
    write_ready(dir_file_, dir_pose(x));
    dir_file_.write(reinterpret_cast<char*>(&entry), sizeof(entry));
}
void AccountData::open_init() {
    bool account_open = false;
    bool dir_open = false;
    if (true){
        std::fstream p(Account_path_, std::ios::in | std::ios::out | std::ios::binary);
        if (p) {
            p.seekg(0, std::ios::end);
            ll size = p.tellg();
            if (size > 0) account_open = true;
        }
        std::fstream q(dir_path_, std::ios::in | std::ios::out | std::ios::binary);
        if (q) {
            dir_open = true;
        }
    }
    if (!account_open || !dir_open) {
        std::fstream new_data(Account_path_,std::ios::in | std::ios::out | std::ios::binary | std::ios::trunc);
        Head = make_headerr();
        new_data.write(reinterpret_cast<char*>(&Head), sizeof(Headerr));
        Block block = make_block();
        new_data.write(reinterpret_cast<char*>(&block), sizeof(block));
        std::fstream new_dir(dir_path_,std::ios::in | std::ios::out | std::ios::binary | std::ios::trunc);
    }
    Account_file_.open(Account_path_, std::ios::in | std::ios::out | std::ios::binary);
    dir_file_.open(dir_path_, std::ios::in | std::ios::out | std::ios::binary);
}

int AccountData::locate(const Account& account, int n) {
    int l = 0, r = n;
    while (l < r) {
        int mid = (l + r) / 2;
        dirEntry tmp = read_dir(mid);
        if (account_cmp(tmp.min_account, account) <= 0) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    return l - 1;
}
void AccountData::release(ll tag, Block& block) {
    ll next = Head.head_free_num;
    block = make_block();
    block.next = next;
    write_account(tag, block);
    Head.head_free_num = tag;
}
void AccountData::dir_add(ll tag, dirEntry& entry) {
    for (int i = Head.real_size; i > tag; i--) {
        dirEntry tmp = read_dir(i - 1);
        write_dir(i, tmp);
    }
    Head.real_size++;
    write_dir(tag, entry);
}

void AccountData::dir_erase(ll tag) {
    for (int i = tag + 1; i < Head.real_size; i++) {
        dirEntry tmp = read_dir(i);
        write_dir(i - 1, tmp);
    }
    Head.real_size--;
}
int AccountData::block_alloc(Block& block) {
    int tag;
    if (Head.head_free_num == -1) {
        tag = Head.size;
        Head.size++;
    } else {
        tag = Head.head_free_num;
        ll next;
        read_ready(Account_file_, account_pose(tag));
        Account_file_.read(reinterpret_cast<char*>(&next), sizeof(next));
        Head.head_free_num = next;
    }
    write_account(tag, block);
    return tag;
}

void AccountData::block_split(ll tag, ll dir_pose, Block& block) {
    int p = block.size;
    int newsize = p / 2;
    Block newblock = make_block();
    newblock.next = block.next;
    newblock.size = newsize;
    for (int i = 0; i < newsize; i++) {
        newblock.map[i] = block.map[i + p - newsize];
    }

    block.size = p - newsize;
    block.next = block_alloc(newblock);

    std::memset(&block.map[block.size], 0, (p - block.size) * sizeof(Account));
    write_account(tag, block);
    write_account(block.next, newblock);
    dirEntry nextdir{};
    nextdir.min_account = newblock.map[0];
    nextdir.id = block.next;
    dir_add(dir_pose + 1, nextdir);
}
void AccountData::block_merge(ll tag, ll dir_pose, Block& block) {
    while (block.size <= Capacity / 2 && block.next != -1) {
        Block nextblock = read_account(block.next);
        ll next = block.next;
        if (block.size + nextblock.size >= Capacity) break;
        for (int i = 0; i < nextblock.size; i++) {
            block.map[i + block.size] = nextblock.map[i];
        }
        block.next = nextblock.next;
        block.size += nextblock.size;
        write_account(tag, block);
        release(next, nextblock);
        dir_erase(dir_pose + 1);
    }
}
void AccountData::insert(const Account& account) {
    if (Head.real_size == 0) {
        int tag = Head.head_num;
        Block block = make_block();
        if (tag < 0) {
            tag = block_alloc(block);
            Head.head_num = tag;
        }
        block.next = -1;
        block.size = 1;
        block.map[0] = account;
        write_account(tag, block);
        dirEntry dir{};
        dir.min_account = account;
        dir.id = tag;
        dir_add(0, dir);
        return;
    }

    int tar = locate(account, Head.real_size);
    if (tar < 0) tar = 0;

    dirEntry dir = read_dir(tar);
    int target = dir.id;
    Block block = read_account(target);
    int pose = block.size;
    for (int i = 0; i < block.size; ++i) {
        if (account_cmp(block.map[i], account) >= 0) {
            pose = i;
            break;
        }
    }
    block.size++;
    for (int i = block.size - 1; i > pose; --i) {
        block.map[i] = block.map[i - 1];
    }
    block.map[pose] = account;
    if (block.size > Capacity) {
        block_split(target, tar, block);
    } else {
        write_account(target, block);
    }
    if (pose == 0) {
        dir.min_account = account;
        write_dir(tar, dir);
    }
}
void AccountData::erase(const Account& account) {
    int tar = locate(account, Head.real_size);
    if (tar < 0) return;
    dirEntry dir = read_dir(tar);
    int target = dir.id;
    Block block = read_account(target);
    int pose = -1;
    for (int i = 0; i < block.size; ++i) {
        if (account_cmp(block.map[i], account) == 0) {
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
            Head.head_num = next;
        } else {
            dirEntry before = read_dir(tar - 1);
            int before_tag = before.id;
            Block before_block = read_account(before_tag);
            before_block.next = next;
            write_account(before_tag, before_block);
        }
        release(target, block);
        dir_erase(tar);
        return;
    }
    write_account(target, block);
    if (pose == 0) {
        dir.min_account = block.map[0];
        write_dir(tar, dir);
    }
    if (block.size < Capacity / 2) {
        block_merge(target, tar, block);
    }
}
ll AccountData::find(std::string userid, Account& account) {
    if (Head.real_size == 0) return -1;
    Account target = make_account(userid);
    int tar = locate(target, Head.real_size);
    if (tar < 0) tar = 0;
    dirEntry dir = read_dir(tar);
    int progress = dir.id;
    while (progress != -1) {
        Block block = read_account(progress);
        for (int i = 0; i < block.size; ++i) {
            if (string_cmp(block.map[i], userid) == 0) {
                account = block.map[i];
                return account_pose(progress) + i * sizeof(account) + sizeof(ll);
            }
        }
        progress = block.next;
    }
    return -1;
}
void AccountData::init() {
    if (exists("root"))return;
    std::string id = "root", password = "sjtu";
    Account account = make_account(id, "sjtu","", 7);
    insert(account);
};
bool AccountData::exists(std::string userid) {
    Account account{};
    return !(find(userid, account) == -1);
};
int AccountData::getAuthority(std::string userid) {
    Account account{};
    if (find(userid, account) == -1)return -1;
    return account.privilege;
};
bool AccountData::checkPassword(std::string userid, std::string password) {
    Account account{};
    if (find(userid, account) == -1)return false;
    if (account.password_len != password.size()) return false;
    return (memcmp(account.password, password.c_str(), account.password_len) == 0);
};
bool AccountData::addAccount(std::string userid, std::string password, int privilege, std::string username) {
    Account account = make_account(userid, password, username, privilege);
    if (find(userid, account) != -1)return false;
    insert(account);
    return true;
};
bool AccountData::deleteAccount(std::string userid) {
    Account account = make_account(userid);
    if (find(userid, account) == -1)return false;
    erase(account);
    return true;
};
bool AccountData::changePassword(std::string userid, std::string newPassword) {
    Account account = make_account(userid);
    ll pose = find(userid, account);
    if (pose == -1)return false;
    memset(account.password, 0, sizeof(account.password));
    account.password_len = newPassword.size();
    memcpy(account.password, newPassword.c_str(), account.password_len);
    Account_file_.seekp(pose);
    Account_file_.write(reinterpret_cast<char*>(&account), sizeof(Account));
    return true;
};