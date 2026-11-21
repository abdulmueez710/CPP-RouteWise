#ifndef PARCEL_H
#define PARCEL_H
// Parcel.h - parcel record. ParcelManager owns every Parcel; the hash table, BST,
// AVL tree, queue and heap only hold non-owning references (pointers or IDs).
#include <string>

enum ParcelStatus
{
    ST_REGISTERED = 0,
    ST_QUEUED_NORMAL = 1,
    ST_QUEUED_URGENT = 2,
    ST_IN_TRANSIT = 3,
    ST_DELIVERED = 4
};

const char *statusToString(int s);

struct Parcel
{
    int trackingId;
    int customerId;
    std::string source;
    std::string destination;
    double weight;
    int priority;   // 1 (lowest) .. 5 (highest)
    int status;     // ParcelStatus
    int urgentSeq;  // arrival sequence in the urgent heap (0 if none)
    int dispatchNo; // dispatch order number (0 if not dispatched)

    Parcel(int t, int c, const std::string &s, const std::string &d, double w, int p, int st);
    ~Parcel();
    Parcel(const Parcel &) = delete;
    Parcel &operator=(const Parcel &) = delete;
};

#endif