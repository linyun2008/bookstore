#include <iostream>
#include "System.h"
#include <sstream>
#include <iomanip>
#include <unordered_set>
#include <ctype.h>
bool ASCIIcheck(std::string s) {
    for (int i = 0; i < s.size(); i++) {
        if (s[i] < 33 || s[i] > 126) return false;
    }
    return true;
}
bool IDcheck(std::string s) {
    for (int i = 0; i < s.size(); i++) {
        if ((s[i] < '0' || s[i] > '9') && (s[i] < 'A' || s[i] > 'Z') && (s[i] < 'a' || s[i] > 'z') && (s[i] != '_')) return false;
    }
    return true;
}
bool namecheck(std::string s) {
    for (int i = 0; i < s.size(); i++) {
        if (s[i] < 33 || s[i] > 126) return false;
        if (s[i] == '"') return false;
    }
    return true;
}
void spaceclear(std::string& s) {
    int left = 0;
    while (left < s.size() && (s[left] == ' ')) {
        left++;
    }
    int right = s.size();
    while (right > left && (s[right - 1] == ' ')) {
        right--;
    }
    s = s.substr(left, right - left);
}
bool quote(std::istringstream& ss, std::string& key) {
    char p;
    if (!ss.get(p) || p != '"') return false;
    while (ss.get(p)) {
        if (p == '"') {
            if (ss.get(p)) {
                if (p != ' ') return false;
            }
            return true;
        }
        key += p;
    }
    return false;
}
bool condition_parser(const std::string& rest, std::string& method, std::string& key) {
    std::istringstream ss(rest);
    std::string left;
    spaceclear(left);
    if (!std::getline(ss, left, '=')) return false;
    if (left == "-ISBN") {
        if (!(ss >> key)) return false;
        if (key.size() > 20) return false;
        if (!ASCIIcheck(key)) return false;
        method = "isbn";
    } else if (left == "-name") {
        if (!quote(ss,key)) return false;
        if (key.size() > 60) return false;
        if (!namecheck(key)) return false;
        method = "bookname";
    } else if (left == "-author") {
        if (!quote(ss, key)) return false;
        if (key.size() > 60) return false;
        if (!namecheck(key)) return false;
        method = "author";
    } else if (left == "-keyword") {
        if (!quote(ss, key)) return false;
        if (key.size() > 60) return false;
        if (!namecheck(key)) return false;
        if (key.find('|') != std::string::npos) return false;
        method = "keyword";
    } else {
        return false;
    }
    if (key.empty()) return false;
    std::string ex;
    if (ss >> ex) return false;
    return true;
}
bool KeywordJudge(const std::string& s) {
    std::unordered_set<std::string> set;
    if (s.empty() || s.size() > 60) return false;
    std::string tmp;
    for (int i = 0; i < s.size(); i++) {
        if (s[i] == '|') {
            if (tmp.empty()) return false;
            if (set.find(tmp) != set.end()) return false;
            set.insert(tmp);
            tmp.clear();
        } else {
            tmp += s[i];
        }
    }
    if (tmp.size() == 0) return false;
    if (set.find(tmp) != set.end()) return false;
    set.insert(tmp);
    return true;
}
bool PriceJudge(const std::string& s) {
    if (s.size() == 0 || s.size() > 13) return false;
    auto p = s.find('.');
    if (p == std::string::npos) {
        for (int i = 0; i < s.size(); i++) {
            if (s[i] < '0' || s[i] > '9') return false;
        }
        return true;
    }
    if (s.find('.',p + 1) != std::string::npos) return false;
    if (p == 0 || p == s.size() - 1) return false;
    if (s.size() - 1 - p > 2) return false;
    for (int i = 0; i < s.size(); i++) {
        if (i != p && (s[i] < '0' || s[i] > '9')) return false;
    }
    return true;
}
int main() {
    std::ios::sync_with_stdio(0);std::cin.tie(0);std::cout.tie(0);
    System system;
    std::string order;
    while (std::getline(std::cin, order)) {
        bool space = false;
        for (int i = 0; i < order.size(); i++) {
            if (isspace((unsigned char)order[i]) && order[i] != ' ') {
                space = true;
                break;
            }
        }
        if (space) {
            std::cout << "Invalid\n";
            continue;
        }
        std::istringstream ss(order);
        std::string first;
        if (!(ss >> first)) {
            continue;
        }
        if (first == "quit" || first == "exit") {
            std::string ex;
            if (ss >> ex) {
                std::cout << "Invalid\n";
                continue;
            }
            return 0;
        }else if (first == "su" ) {
            std::string userID;
            std::string password;
            if (!(ss >> userID)) {
                std::cout << "Invalid\n";
                continue;
            }
            if (userID.size() > 30 || !IDcheck(userID)) {
                std::cout << "Invalid\n";
                continue;
            }
            bool tag = (bool)(ss >> password);
            std::string ex;
            if (ss >> ex) {
                std::cout << "Invalid\n";
                continue;
            }
            if (tag && password.size() > 30 || !IDcheck(password)) {
                std::cout << "Invalid\n";
                continue;
            }
            if (!system.login(userID, password, tag)) {
                std::cout << "Invalid\n";
            }
        }else if (first == "logout") {
            std::string ex;
            if (ss >> ex) {
                std::cout << "Invalid\n";
                continue;
            }
            if (!system.logout()) {
                std::cout << "Invalid\n";
            }
        }else if (first == "register") {
            std::string userID, password, username;
            if (!(ss >> userID >> password >> username)) {
                std::cout << "Invalid\n";
                continue;
            }
            std::string ex;
            if (ss >> ex) {
                std::cout << "Invalid\n";
                continue;
            }
            if (userID.size() > 30 || password.size() > 30 || username.size() > 30) {
                std::cout << "Invalid\n";
                continue;
            }
            if (!IDcheck(userID) || !IDcheck(password) || !ASCIIcheck(username)) {
                std::cout << "Invalid\n";
                continue;
            }
            if (!system.registerAccount(userID, password, username)) {
                std::cout << "Invalid\n";
            }
        }else if (first == "passwd") {
            std::string userID, oldpd, newpd;
            if (!(ss >> userID >> oldpd)) {
                std::cout << "Invalid\n";
                continue;
            }
            if (userID.size() > 30 || oldpd.size() > 30 || !IDcheck(userID) || !IDcheck(oldpd)) {
                std::cout << "Invalid\n";
                continue;
            }
            if (ss >> newpd) {
                std::string ex;
                if (ss >> ex) {
                    std::cout << "Invalid\n";
                    continue;
                }
                if (newpd.size() > 30 || !IDcheck(newpd)) {
                    std::cout << "Invalid\n";
                    continue;
                }
                if(!system.changePassword(userID, oldpd, newpd)) {
                    std::cout << "Invalid\n";
                }
            }else {
                if (oldpd.size() > 30) {
                    std::cout << "Invalid\n";
                    continue;
                }
                if (!system.changePassword(userID, "", oldpd)) {
                    std::cout << "Invalid\n";
                }
            }
        }else if (first == "useradd") {
            std::string userID, password, username;
            std::string Privilege;
            if (!(ss >> userID >> password >> Privilege >> username)) {
                std::cout << "Invalid\n";
                continue;
            }
            std::string ex;
            if (ss >> ex) {
                std::cout << "Invalid\n";
                continue;
            }
            if (userID.size() > 30 || password.size() > 30 || username.size() > 30) {
                std::cout << "Invalid\n";
                continue;
            }
            if (!IDcheck(userID) || !IDcheck(password) || !ASCIIcheck(username)) {
                std::cout << "Invalid\n";
                continue;
            }
            if (Privilege.size() > 1) {
                std::cout << "Invalid\n";
                continue;
            }
            int privilege = 0;
            std::istringstream nss(Privilege);
            if (!(nss >> privilege)) {
                std::cout << "Invalid\n";
                continue;
            }
            if (privilege != 1 && privilege != 3 && privilege != 7) {
                std::cout << "Invalid\n";
                continue;
            }
            if (!system.addAccount(userID, password, privilege, username)) {
                std::cout << "Invalid\n";
            }
        }else if (first =="delete") {
            std::string userID;
            if (!(ss >> userID)) {
                std::cout << "Invalid\n";
                continue;
            }
            if (userID.size() > 30 || !IDcheck(userID)) {
                std::cout << "Invalid\n";
                continue;
            }
            std::string ex;
            if (ss >> ex) {
                std::cout << "Invalid\n";
                continue;
            }
            if (!system.deleteAccount(userID)) {
                std::cout << "Invalid\n";
            }
        }else if (first == "show") {
            std::string rest;
            std::getline(ss, rest);
            spaceclear(rest);
            if (rest.empty()) {
                if (!system.show("all")) {
                    std::cout << "Invalid\n";
                }
                continue;
            }
            std::istringstream nss(rest);
            std::string head;
            nss >> head;
            if (head == "finance") {
                std::string count;
                if (nss >> count) {
                    bool valid = true;
                    for (int i = 0; i < count.size(); i++) {
                        if (count[i] < '0' || count[i] > '9') {
                            valid = false;
                            break;
                        }
                    }
                    if (count.size() > 10) {
                        valid = false;
                    }
                    if (!valid) {
                        std::cout << "Invalid\n";
                        continue;
                    }
                    std::istringstream nnss(count);
                    int realcount = 0;
                    if (!(nnss >> realcount)) {
                        std::cout << "Invalid\n";
                        continue;
                    }
                    if (realcount < 0) {
                        std::cout << "Invalid\n";
                        continue;
                    }
                    std::string ex;
                    if (nss >> ex) {
                        std::cout << "Invalid\n";
                        continue;
                    }
                    if (!system.showFinance(realcount, true)) {
                        std::cout << "Invalid\n";
                    }
                    continue;
                }else {
                    if (!system.showFinance(0, false)) {
                        std::cout << "Invalid\n";
                    }
                    continue;
                }
            }
            std::string method, key;
            std::string ex;
            if (!condition_parser(rest, method, key)) {
                std::cout << "Invalid\n";
                continue;
            }
            if (!system.show(method, key)) {
                std::cout << "Invalid\n";
                continue;
            }
        }else if (first == "buy") {
            std::string isbn;
            std::string number;
            if (!(ss >> isbn >> number)) {
                std::cout << "Invalid\n";
                continue;
            }
            if (isbn.size() > 20 || !ASCIIcheck(isbn)) {
                std::cout << "Invalid\n";
                continue;
            }
            std::string ex;
            if (ss >> ex) {
                std::cout << "Invalid\n";
                continue;
            }
            bool valid = true;
            for (int i = 0; i < number.size(); i++) {
                if (number[i] > '9' || number[i] < '0') {
                    valid = false;
                    break;
                }
            }
            if (number.size() > 10) {
                valid = false;
            }
            if (!valid) {
                std::cout << "Invalid\n";
                continue;
            }
            int quantity = 0;
            std::istringstream nss(number);
            if (!(nss >> quantity)) {
                std::cout << "Invalid\n";
                continue;
            }
            if (quantity <= 0) {
                std::cout << "Invalid\n";
                continue;
            }
            if (!system.buyBook(isbn, quantity)) {
                std::cout << "Invalid\n";
                continue;
            }
        }else if (first == "select") {
            std::string isbn;
            if (!(ss >> isbn)) {
                std::cout << "Invalid\n";
                continue;
            }
            if (isbn.size() > 20 || !ASCIIcheck(isbn)) {
                std::cout << "Invalid\n";
                continue;
            }
            std::string ex;
            if (ss >> ex) {
                std::cout << "Invalid\n";
                continue;
            }
            if (!system.selectBook(isbn)) {
                std::cout << "Invalid\n";
                continue;
            }
        }else if (first == "modify") {
            std::string rest;
            std::getline(ss, rest);
            spaceclear(rest);
            Book newbook = system.getSelect();
            if (rest.empty()) {
                std::cout << "Invalid\n";
                continue;
            }
            if (newbook.ISBN_len == 0) {
                std::cout << "Invalid\n";
                continue;
            }
            bool valid = true;
            std::istringstream nss(rest);
            std::string tmp;
            std::unordered_set<std::string> set;
            while (std::getline(nss, tmp,'=')) {
                spaceclear(tmp);
                if (set.find(tmp) != set.end()) {
                    valid = false;
                    break;
                }
                set.insert(tmp);
                std::string key;
                if (tmp == "-name" || tmp == "-author" || tmp == "-keyword") {
                    if (!quote(nss, key)) {
                        valid = false;
                        break;
                    }
                }else if (tmp == "-ISBN" || tmp == "-price") {
                    if (!(nss >> key)) {
                        valid = false;
                        break;
                    }
                }else {
                    valid = false;
                    break;
                }
                if (key.size() == 0) {
                    valid = false;
                    break;
                }
                if (tmp == "-ISBN") {
                    if (key == std::string(system.getSelect().ISBN, system.getSelect().ISBN_len)) {
                        valid = false;
                        break;
                    }
                    if (key.size() > 20 || !ASCIIcheck(key)) {
                        valid = false;
                        break;
                    }
                    std::memset(newbook.ISBN, 0, 20);
                    std::memcpy(newbook.ISBN, key.c_str(), key.size());
                    newbook.ISBN_len = key.size();
                } else if (tmp == "-name") {
                    if (key.size() > 60 || !namecheck(key)) {
                        valid = false;
                        break;
                    }
                    std::memset(newbook.Bookname, 0, 60);
                    std::memcpy(newbook.Bookname, key.c_str(), key.size());
                    newbook.Bookname_len = key.size();
                } else if (tmp == "-author") {
                    if (key.size() > 60 || !namecheck(key)) {
                        valid = false;
                        break;
                    }
                    std::memset(newbook.Author, 0, 60);
                    std::memcpy(newbook.Author, key.c_str(), key.size());
                    newbook.Author_len = key.size();
                } else if (tmp == "-keyword") {
                    if (!KeywordJudge(key) || !namecheck(key)) {
                        valid = false;
                        break;
                    }
                    if (key.size() > 60) {
                        valid = false;
                        break;
                    }
                    std::memset(newbook.keyword, 0, 60);
                    std::memcpy(newbook.keyword, key.c_str(), key.size());
                    newbook.keyword_len = key.size();
                } else if (tmp == "-price") {
                    if (!PriceJudge(key)) {
                        valid = false;
                        continue;
                    }
                    std::istringstream nnss(key);
                    if (!(nnss >> newbook.price)) {
                        valid = false;
                        break;
                    }
                }
            }
            if (!valid ||!system.modifyBook(newbook)) {
                std::cout << "Invalid\n";
                continue;
            }
            continue;
        }else if (first == "import") {
            int quantity = 0;
            std::string cost;
            std::string number;
            double totalCost = 0;
            if (!(ss >> number >> cost)) {
                std::cout << "Invalid\n";
                continue;
            }
            std::string ex;
            if (ss >> ex) {
                std::cout << "Invalid\n";
                continue;
            }
            if (!PriceJudge(cost)) {
                std::cout << "Invalid\n";
                continue;
            }
            std::istringstream nss(cost);
            if (!(nss >> totalCost)) {
                std::cout << "Invalid\n";
                continue;
            }
            bool valid = true;
            for (int i = 0; i < number.size(); i++) {
                if (number[i] > '9' || number[i] < '0') {
                    valid = false;
                    break;
                }
            }
            if (number.size() > 10) {
                valid = false;
            }
            if (!valid) {
                std::cout << "Invalid\n";
                continue;
            }
            std::istringstream nnss(number);
            if (!(nnss >> quantity)) {
                std::cout << "Invalid\n";
                continue;
            }
            if (quantity <= 0) {
                std::cout << "Invalid\n";
                continue;
            }
            if (!system.importBook(quantity, totalCost)) {
                std::cout << "Invalid\n";
                continue;
            }
        }else {
            std::cout << "Invalid\n";
        }
    }
}