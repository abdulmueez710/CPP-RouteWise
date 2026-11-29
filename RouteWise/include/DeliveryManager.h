#pragma once
// Team Member: Member 2 (Task ID: RW-201..204)

#ifndef DELIVERY_MANAGER_H
#define DELIVERY_MANAGER_H

#include <iostream>
#include <iomanip>
#include <string>
#include "Models.h"
#include "Queue.h"
#include "PriorityHeap.h"
#include "LinkedList.h"
#include "Stack.h"

using namespace std;

// Team Member: Member 2 (Task ID: RW-201..204)

class DeliveryManager {
private:
    Queue<Parcel*> normalQueue;
    PriorityHeap<UrgentRequest> urgentHeap;
    LinkedList<Parcel*> completedHistory;
    Stack<UndoRecord> undoStack;

    bool removeParcelFromNormalQueue(Parcel* target);
    bool removeParcelFromUrgentHeap(Parcel* target);
    void prependToNormalQueue(Parcel* parcel);

public:
    DeliveryManager();
    ~DeliveryManager();

    void scheduleParcel(Parcel* parcel, bool recordUndo = true);
    void loadCompletedParcel(Parcel* parcel);

    Parcel* dispatchNextUrgent();
    Parcel* dispatchNextNormal();
    bool undoLastAction(string& summaryOut);

    void displayPendingNormal() const;
    void displayPendingUrgent() const;
    void displayCompletedHistory() const;
    void displayUndoHistory() const;

    int getNormalQueueCount() const;
    int getUrgentHeapCount() const;
    int getCompletedCount() const;
    int getUndoStackCount() const;

    void clear();
};

#endif
