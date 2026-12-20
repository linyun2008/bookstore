#include "Journal.h"
int Journal::count = 0;
ll pay_pose(ll x) {
    return sizeof(int) + (x - 1) * sizeof(payment);
}
void Journal::open_init() {
    bool pa_open = false;
    bool op_open = false;
    if (true) {
        std::fstream p(payment_path, std::ios::in | std::ios::out | std::ios::binary);
        if (p) {
            p.seekg(0,std::ios::end);
            ll size = p.tellg();
            if (size > 0) pa_open = true;
        }
        std::fstream q(operation_path, std::ios::in | std::ios::out | std::ios::binary);
        if (q) {
            op_open = true;
        }
    }
    if (!pa_open || !op_open) {
        std::ofstream new_data_file(payment_path, std::ios::in | std::ios::out | std::ios::binary | std::ios::trunc);
        count = 0;
        new_data_file.write(reinterpret_cast<char*>(&count),sizeof(int));
        std::ofstream new_dir_file(operation_path, std::ios::in | std::ios::out | std::ios::binary | std::ios::trunc);
    }
    payment_file.open(payment_path, std::ios::in | std::ios::out | std::ios::binary);
    operation_file.open(operation_path, std::ios::in | std::ios::out | std::ios::binary);
}
Journal::Journal(std::string path1, std::string path2) {
    payment_path = path1;
    operation_path = path2;
    open_init();
    payment_file.seekg(0);
    payment_file.read(reinterpret_cast<char*>(&count),sizeof(int));
}
Journal::~Journal() {
    payment_file.seekp(0);
    payment_file.write(reinterpret_cast<char*>(&count),sizeof(int));
    payment_file.close();
    operation_file.close();
}

void Journal::add_payment(double pay) {
    payment record{};
    record.pay = pay;
    record.id = count;
    payment_file.seekp(pay_pose(count + 1));
    payment_file.write(reinterpret_cast<char*>(&record),sizeof(record));
    count++;
}

payrecord Journal::calc_payment(int num) {
    int st = count;
    int end = count - num;
    payrecord result{0,0};
    payment record{};
    for (int i = st; i > end; i--) {
        payment_file.seekg(pay_pose(i));
        payment_file.read(reinterpret_cast<char*>(&record),sizeof(record));
        if (record.pay > 0) {
            result.income += record.pay;
        }else {
            result.cost += record.pay;
        }
    }
    return result;
}

int Journal::getcount() {
    return count;
}
