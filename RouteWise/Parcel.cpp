// Parcel.cpp
#include "Parcel.h"
#include "MemTracker.h"

const char *statusToString(int s)
{
    switch (s)
    {
    case ST_REGISTERED:
        return "Registered";
    case ST_QUEUED_NORMAL:
        return "Queued (Normal)";
    case ST_QUEUED_URGENT:
        return "Queued (Urgent)";
    case ST_IN_TRANSIT:
        return "In Transit";
    case ST_DELIVERED:
        return "Delivered";
    }
    return "Unknown";
}

Parcel::Parcel(int t, int c, const std::string &s, const std::string &d, double w, int p, int st)
    : trackingId(t), customerId(c), source(s), destination(d), weight(w),
      priority(p), status(st), urgentSeq(0), dispatchNo(0)
{
    // g_liveParcels++;
}

Parcel::~Parcel()
{
    // g_liveParcels--;
}