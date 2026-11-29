// =========================================================
// Team Member: Member 1 (Task ID: RW-101)
// Responsibility: Core domain models (Customer, Parcel, UrgentRequest, UndoRecord)
// Integrated In: HashTable, DeliveryManager, ParcelTrees, RouteWiseSystem, main.cpp
// =========================================================

#ifndef MODELS_H
#define MODELS_H

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// =========================================================
// Team Member: Member 1 (Task ID: RW-101)
// Responsibility: Represents a registered sender/receiver customer
// Integrated In: RouteWiseSystem, main.cpp
// =========================================================
struct Customer {
    int customerId;
    string name;
    string phone;
    string address;
    int locationId;

    Customer();
    Customer(int id, const string& fullName, const string& phoneNum,
             const string& addr, int locId);

    void displayRow() const;
};

// =========================================================
// Team Member: Member 1 (Task ID: RW-101)
// Responsibility: Represents a delivery parcel tracked across all subsystems
// Integrated In: HashTable, DeliveryManager, ParcelTrees, RouteWiseSystem
// =========================================================
struct Parcel {
    int parcelId;
    int senderId;
    int receiverId;
    int originLocationId;
    int destinationLocationId;
    double weight;
    int priority;          // 1 = Normal; 2..5 = Urgent Tier (5 highest)
    string status;
    int arrivalSequence;

    Parcel();
    Parcel(int id, int sId, int rId, int originId, int destId,
           double wt, int prio, const string& initialStatus, int seq);

    bool isUrgent() const;
    string getPriorityLabel() const;
    void displaySummaryRow() const;
    void displayDetailed() const;
};

// =========================================================
// Team Member: Member 2 (Task ID: RW-204)
// Responsibility: Priority heap entry ordering urgent parcels by priority & arrival
// Integrated In: DeliveryManager, PriorityHeap.h
// =========================================================
struct UrgentRequest {
    Parcel* parcel;
    int priority;
    int arrivalSequence;

    UrgentRequest();
    UrgentRequest(Parcel* p, int prio, int seq);

    // Returns true if this request must be dispatched before 'other'
    bool operator<(const UrgentRequest& other) const;
    bool operator==(const UrgentRequest& other) const;
};

enum UndoActionType {
    UNDO_NONE = 0,
    UNDO_SCHEDULE_NORMAL,
    UNDO_SCHEDULE_URGENT,
    UNDO_DISPATCH_NORMAL,
    UNDO_DISPATCH_URGENT
};

// =========================================================
// Team Member: Member 1 (Task ID: RW-101) & Member 2 (Task ID: RW-203)
// Responsibility: Stores reversible scheduling/dispatch state for Undo Stack
// Integrated In: DeliveryManager, Stack.h
// =========================================================
struct UndoRecord {
    UndoActionType actionType;
    Parcel* parcel;
    string previousStatus;
    string newStatus;
    string description;

    UndoRecord();
    UndoRecord(UndoActionType type, Parcel* p, const string& prevStatus,
               const string& currStatus, const string& desc);
};

#endif
