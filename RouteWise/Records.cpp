// Records.cpp
#include "Records.h"

DeliveryRecord::DeliveryRecord()
    : trackingId(0), customerId(0), weight(0), priority(0), completionNo(0) {}

const char *opToString(int op)
{
    switch (op)
    {
    case OP_ADD_NORMAL:
        return "Add Normal Request";
    case OP_ADD_URGENT:
        return "Add Urgent Request";
    case OP_PROCESS:
        return "Process Delivery";
    case OP_DELIVER:
        return "Mark Delivered";
    }
    return "Unknown";
}

UndoRecord::UndoRecord()
    : op(0), trackingId(0), prevStatus(0), newStatus(0), urgentSeq(0),
      priority(0), dispatchNo(0), wasUrgent(false) {}