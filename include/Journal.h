#ifndef BOOKSTORE_JOURNAL_H
#define BOOKSTORE_JOURNAL_H
#include <fstream>
#include <iostream>
using ll = long long;
struct payment {
    int id;
    double pay;
};
struct operation {

};
struct payrecord {
    double income;
    double cost;
};
class Journal {
private:
    static int count;
    std::fstream payment_file;
    std::fstream operation_file;
    std::string payment_path;
    std::string operation_path;
    void open_init();
public:
    Journal(std::string path1, std::string path2);
    ~Journal();
    void add_payment(double pay);
    payrecord calc_payment(int num);
    int getcount();
};
#endif //BOOKSTORE_JOURNAL_H
