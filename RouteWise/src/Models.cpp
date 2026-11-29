#include "../include/Models.h"

// =========================================================
// Team Member: Member 1 (Task ID: RW-101)
// Core domain model implementations
// =========================================================

// --------------------- Customer ---------------------

Customer::Customer()
{
    customerId = 0;
    name = "";
    phone = "";
    address = "";
    locationId = 0;
}

Customer::Customer(int id, const string& fullName,
                   const string& phoneNum, const string& addr,
                   int locId)
{
    customerId = id;
    name = fullName;
    phone = phoneNum;
    address = addr;
    locationId = locId;
}

void Customer::displayRow() const
{
    cout << left
         << setw(8) << customerId
         << setw(22) << name
         << setw(16) << phone
         << setw(12) << locationId
         << address << endl;
}

// --------------------- Parcel ---------------------

Parcel::Parcel()
{
    parcelId = 0;
    senderId = 0;
    receiverId = 0;
    originLocationId = 0;
    destinationLocationId = 0;
    weight = 0.0;
    priority = 1;
    status = "Unscheduled";
    arrivalSequence = 0;
}

Parcel::Parcel(int id, int sId, int rId,
               int originId, int destId,
               double wt, int prio,
               const string& initialStatus, int seq)
{
    parcelId = id;
    senderId = sId;
    receiverId = rId;
    originLocationId = originId;
    destinationLocationId = destId;
    weight = wt;
    priority = prio;
    status = initialStatus;
    arrivalSequence = seq;
}

bool Parcel::isUrgent() const
{
    return priority > 1;
}

string Parcel::getPriorityLabel() const
{
    if (priority <= 1)
    {
        return "Normal";
    }

    return "Urgent (Tier " + to_string(priority) + ")";
}

void Parcel::displaySummaryRow() const
{
    cout << left
         << setw(8) << parcelId
         << setw(9) << senderId
         << setw(10) << receiverId
         << setw(8) << originLocationId
         << setw(8) << destinationLocationId
         << setw(9) << fixed << setprecision(2) << weight
         << setw(14) << getPriorityLabel()
         << setw(17) << status
         << arrivalSequence << endl;
}

void Parcel::displayDetailed() const
{
    cout << "\n  -------- Parcel Details --------" << endl;
    cout << "  Parcel ID          : " << parcelId << endl;
    cout << "  Sender ID          : " << senderId << endl;
    cout << "  Receiver ID        : " << receiverId << endl;
    cout << "  Origin Location    : " << originLocationId << endl;
    cout << "  Destination        : " << destinationLocationId << endl;
    cout << "  Weight             : " << fixed << setprecision(2)
         << weight << " kg" << endl;
    cout << "  Priority           : " << getPriorityLabel() << endl;
    cout << "  Status             : " << status << endl;
    cout << "  Arrival Sequence   : " << arrivalSequence << endl;
    cout << "  --------------------------------" << endl;
}

// --------------------- UrgentRequest ---------------------

UrgentRequest::UrgentRequest()
{
    parcel = nullptr;
    priority = 1;
    arrivalSequence = 0;
}

UrgentRequest::UrgentRequest(Parcel* p, int prio, int seq)
{
    parcel = p;
    priority = prio;
    arrivalSequence = seq;
}

bool UrgentRequest::operator<(const UrgentRequest& other) const
{
    // Higher priority number means greater urgency.
    // The heap is a min-heap, so reverse priority comparison.
    if (priority != other.priority)
    {
        return priority > other.priority;
    }

    // Earlier arrival gets dispatched first when priorities tie.
    return arrivalSequence < other.arrivalSequence;
}

bool UrgentRequest::operator==(const UrgentRequest& other) const
{
    return parcel == other.parcel &&
           priority == other.priority &&
           arrivalSequence == other.arrivalSequence;
}

// --------------------- UndoRecord ---------------------

UndoRecord::UndoRecord()
{
    actionType = UNDO_NONE;
    parcel = nullptr;
    previousStatus = "";
    newStatus = "";
    description = "";
}

UndoRecord::UndoRecord(UndoActionType type, Parcel* p,
                       const string& prevStatus,
                       const string& currStatus,
                       const string& desc)
{
    actionType = type;
    parcel = p;
    previousStatus = prevStatus;
    newStatus = currStatus;
    description = desc;
}
