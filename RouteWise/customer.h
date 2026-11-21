#ifndef CUSTOMER_H
#define CUSTOMER_H
// Customer.h - customer record (always allocated with new by CustomerManager).
#include <string>

struct Customer
{
    int id;
    std::string name;
    std::string phone;
    std::string address;

    Customer(int i, const std::string &n, const std::string &p, const std::string &a);
    ~Customer();
    Customer(const Customer &) = delete;
    Customer &operator=(const Customer &) = delete;
};

#endif