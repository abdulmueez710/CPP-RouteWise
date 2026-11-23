#pragma once
#include "Parcel.h"   // struct Parcel (teammate implementation)

// One node in the queue's linked list.
// data is a borrowed pointer — this node does NOT own the Parcel.
struct QueueNode
{
    Parcel*    data;
    QueueNode* next;
};

// FIFO queue for normal delivery requests.
// Nodes are created by enqueue() and freed by dequeue() / destructor.
// The Parcel* pointers inside nodes are NOT deleted here; main() owns them.
class DeliveryQueue
{
private:
    QueueNode* front;   // oldest node, next to be dequeued
    QueueNode* rear;    // newest node, last one enqueued
    int        count;

public:
    DeliveryQueue();
    ~DeliveryQueue();

    void     enqueue(Parcel* parcel);
    Parcel*  dequeue();          // returns nullptr if empty
    Parcel*  peek()    const;    // returns front without removing it
    bool     isEmpty() const;
    int      getSize() const;
    void     display() const;
};

