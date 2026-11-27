#ifndef RECORDS_H
#define RECORDS_H
// Records.h - small plain records stored inside the custom data structures.
#include <string>

// One completed delivery (stored in the history linked list).
struct DeliveryRecord
{
    int trackingId;
    int customerId;
    std::string customerName;
    std::string source;
    std::string destination;
    double weight;
    int priority;
    std::string deliveredAt;
    int completionNo;
    DeliveryRecord();
};

// Status-changing operations that can be undone.
enum UndoOp
{
    OP_ADD_NORMAL = 1,
    OP_ADD_URGENT = 2,
    OP_PROCESS = 3,
    OP_DELIVER = 4
};

const char *opToString(int op);

// Everything needed to reverse one operation (stored on the undo stack).
struct UndoRecord
{
    int op;
    int trackingId;
    int prevStatus;
    int newStatus;
    int urgentSeq;  // urgent arrival sequence (to put the entry back in the heap)
    int priority;   // parcel priority at the time
    int dispatchNo; // dispatch number given by PROCESS
    bool wasUrgent; // PROCESS: did it come from the heap (true) or the queue (false)?
    UndoRecord();
};

// Entry of the urgent max-heap.
struct UrgentEntry
{
    int trackingId;
    int priority;
    int seq; // arrival sequence number: smaller = arrived earlier
};

#endif