#include "DeliveryQueue.h"
#include "Parcel.h"
#include <iostream>
using namespace std;

// ============================================================
//  Constructor — empty queue
// ============================================================
DeliveryQueue::DeliveryQueue()
    : front(nullptr), rear(nullptr), count(0)
{
}

// ============================================================
//  Destructor — frees all QueueNode objects.
//  NOTE: does NOT delete the Parcel* pointers; main() owns them.
// ============================================================
DeliveryQueue::~DeliveryQueue()
{
    QueueNode* current = front;
    while (current != nullptr)
    {
        QueueNode* next = current->next;
        delete current;          // free the node wrapper only
        current = next;
    }
    front = nullptr;
    rear  = nullptr;
    count = 0;
}

// ============================================================
//  enqueue — adds parcel to the rear of the queue  O(1)
// ============================================================
void DeliveryQueue::enqueue(Parcel* parcel)
{
    QueueNode* node = new QueueNode();
    node->data = parcel;
    node->next = nullptr;

    if (rear == nullptr)
    {
        // Queue was empty; new node is both front and rear
        front = node;
        rear  = node;
    }
    else
    {
        // Link the new node after the current rear, then advance rear
        rear->next = node;
        rear       = node;
    }
    count++;
}

// ============================================================
//  dequeue — removes and returns the front parcel  O(1)
//  Returns nullptr if the queue is empty.
// ============================================================
Parcel* DeliveryQueue::dequeue()
{
    if (front == nullptr)
    {
        cout << "[Queue] Queue is empty. Nothing to dequeue.\n";
        return nullptr;
    }

    QueueNode* removed = front;
    Parcel*    parcel  = removed->data;

    front = front->next;
    if (front == nullptr)
        rear = nullptr;   // queue is now empty; reset rear too

    delete removed;       // free the node wrapper
    count--;
    return parcel;
}

// ============================================================
//  peek — returns the front parcel without removing it  O(1)
// ============================================================
Parcel* DeliveryQueue::peek() const
{
    if (front == nullptr)
    {
        cout << "[Queue] Queue is empty. Nothing to peek.\n";
        return nullptr;
    }
    return front->data;
}

// ============================================================
//  isEmpty
// ============================================================
bool DeliveryQueue::isEmpty() const
{
    return front == nullptr;
}

// ============================================================
//  getSize
// ============================================================
int DeliveryQueue::getSize() const
{
    return count;
}

// ============================================================
//  display — prints all queued parcels in arrival order
// ============================================================
void DeliveryQueue::display() const
{
    if (front == nullptr)
    {
        cout << "\n[Normal Queue] No pending normal deliveries.\n";
        return;
    }

    cout << "\n========================================\n";
    cout << "   PENDING NORMAL DELIVERIES (" << count << ")\n";
    cout << "========================================\n";
    cout << "Pos  Tracking ID   Customer ID   Route                    Status\n";
    cout << "---  -----------   -----------   ----------------------   ----------------\n";

    QueueNode* current = front;
    int        pos     = 1;

    while (current != nullptr)
    {
        Parcel* p = current->data;
        cout << pos++           << "    "
             << p->trackingId   << "   "
             << p->customerId   << "        "
             << p->source       << " -> "
             << p->destination  << "   "
             << statusToString(p->status) << "\n";
        current = current->next;
    }
    cout << "========================================\n";
}
