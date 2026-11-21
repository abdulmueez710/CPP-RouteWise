// Customer.cpp
#include "customer.h"
#include "MemTracker.h"

Customer::Customer(int i, const std::string &n, const std::string &p, const std::string &a)
    : id(i), name(n), phone(p), address(a)
{
    g_liveCustomers++;
}

Customer::~Customer()
{
    g_liveCustomers--;
}