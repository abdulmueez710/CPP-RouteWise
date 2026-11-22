#pragma once
#include "Parcel.h"   // struct Parcel (teammate implementation)

// ============================================================
//  QueueNode — a single link in the singly-linked queue chain
// ============================================================
struct QueueNode
{
    Parcel*    data;   // pointer to the parcel owned by main()
    QueueNode* next;   // pointer to the next node toward the rear
};

// ============================================================
//  DeliveryQueue — FIFO queue for normal delivery requests
//
//  Memory ownership rules:
//    - QueueNode objects are created by enqueue() and deleted
//      by dequeue() / the destructor.
//    - The Parcel* pointers inside each node are NOT deleted
//      here; main() owns and deletes them at program exit.
// ============================================================
class DeliveryQueue
{
private:
    QueueNode* front;   // points to the oldest (next-to-process) node
    QueueNode* rear;    // points to the newest (last-enqueued) node
    int        count;   // number of parcels currently in the queue

public:
    // ---- lifecycle ----
    DeliveryQueue();
    ~DeliveryQueue();

    // ---- core FIFO operations ----
    void     enqueue(Parcel* parcel);   // add to rear
    Parcel*  dequeue();                  // remove from front (nullptr if empty)
    Parcel*  peek()    const;            // inspect front without removing
    bool     isEmpty() const;
    int      getSize() const;

    // ---- display ----
    void display() const;   // print all queued parcels in arrival order
};
