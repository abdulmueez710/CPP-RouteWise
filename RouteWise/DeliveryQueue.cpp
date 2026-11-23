#include "DeliveryQueue.h"
#include "Parcel.h"
#include <iostream>
using namespace std;

DeliveryQueue::DeliveryQueue()
    : front(nullptr), rear(nullptr), count(0)
{
}

// Walks the list and deletes every node wrapper.
// Does NOT delete the Parcel* pointers — main() owns those.
DeliveryQueue::~DeliveryQueue()
{
    QueueNode* current = front;
    while (current != nullptr)
    {
        QueueNode* next = current->next;
        delete current;
        current = next;
    }
    front = nullptr;
    rear  = nullptr;
    count = 0;
}

void DeliveryQueue::enqueue(Parcel* parcel)
{
    QueueNode* node = new QueueNode();
    node->data = parcel;
    node->next = nullptr;

    if (rear == nullptr)
    {
        // Empty queue — new node is both front and rear.
        front = node;
        rear  = node;
    }
    else
    {
        rear->next = node;
        rear       = node;
    }
    count++;
}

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
        rear = nullptr;   // queue became empty; must reset rear too

    delete removed;
    count--;
    return parcel;
}

Parcel* DeliveryQueue::peek() const
{
    if (front == nullptr)
    {
        cout << "[Queue] Queue is empty. Nothing to peek.\n";
        return nullptr;
    }
    return front->data;
}

bool DeliveryQueue::isEmpty() const
{
    return front == nullptr;
}

int DeliveryQueue::getSize() const
{
    return count;
}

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

