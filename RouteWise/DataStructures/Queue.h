#ifndef QUEUE_H
#define QUEUE_H
// Queue.h - generic FIFO queue built from singly linked nodes.
// Works for any type T: use Queue<int> for BFS/algorithms, Queue<Parcel*> for delivery queue.
// Template implementation lives here (can't split templates across .cpp).

#include <iostream>
#include "../MemTracker.h"

template <typename T>
class Queue
{
public:
    struct Node
    {
        T     data;
        Node* next;
        Node(const T& d) : data(d), next(nullptr) { g_liveLinearNodes++; }
        ~Node()                                    { g_liveLinearNodes--; }
    };

private:
    Node* head;   // front of queue
    Node* tail;   // rear of queue
    int   count;

public:
    Queue()  : head(nullptr), tail(nullptr), count(0) {}
    ~Queue() { clear(); }

    // no copy — owning a linked list makes copying error-prone
    Queue(const Queue&)            = delete;
    Queue& operator=(const Queue&) = delete;

    // add to the rear
    void enqueue(const T& value)
    {
        Node* n = new Node(value);
        if (tail) tail->next = n; else head = n;
        tail = n;
        count++;
    }

    // add to the front (used by undo operations)
    void enqueueFront(const T& value)
    {
        Node* n = new Node(value);
        n->next = head;
        head = n;
        if (!tail) tail = n;
        count++;
    }

    // remove from the front; returns false if empty
    bool dequeue(T& out)
    {
        if (!head) return false;
        Node* t = head;
        out     = t->data;
        head    = head->next;
        if (!head) tail = nullptr;
        delete t;
        count--;
        return true;
    }

    // look at the front without removing it; returns false if empty
    bool peek(T& out) const
    {
        if (!head) return false;
        out = head->data;
        return true;
    }

    bool isEmpty()  const { return head == nullptr; }
    int  size()     const { return count; }
    int  getSize()  const { return count; } // alias kept for compatibility

    // check if value is anywhere in the queue
    bool contains(const T& value) const
    {
        for (Node* p = head; p; p = p->next)
            if (p->data == value) return true;
        return false;
    }

    // remove the first node that holds 'value' (used by undo)
    bool removeValue(const T& value)
    {
        Node* prev = nullptr;
        Node* cur  = head;
        while (cur && cur->data != value)
        {
            prev = cur;
            cur  = cur->next;
        }
        if (!cur) return false;
        if (prev) prev->next = cur->next;
        else      head       = cur->next;
        if (cur == tail) tail = prev;
        delete cur;
        count--;
        return true;
    }

    // get element by position (0 = front) without removing; false if out of range
    bool getAt(int index, T& out) const
    {
        if (index < 0 || index >= count) return false;
        Node* p = head;
        for (int i = 0; i < index; i++) p = p->next;
        out = p->data;
        return true;
    }

    // delete all nodes
    void clear()
    {
        while (head)
        {
            Node* t = head;
            head    = head->next;
            delete t;
        }
        tail  = nullptr;
        count = 0;
    }

    // generic display — prints raw values in FRONT -> ... -> REAR order
    void display() const
    {
        if (!head)
        {
            std::cout << "  (queue is empty)\n";
            return;
        }
        std::cout << "  FRONT -> ";
        for (Node* p = head; p; p = p->next)
            std::cout << p->data << " -> ";
        std::cout << "REAR\n";
    }
};

// Specialised display for Queue<Parcel*> — shows full delivery info.
// Defined here as a free function to avoid partial template specialisation complexity.
#include "../Parcel.h"
inline void displayDeliveryQueue(const Queue<Parcel*>& q)
{
    if (q.isEmpty())
    {
        std::cout << "\n[Normal Queue] No pending normal deliveries.\n";
        return;
    }

    std::cout << "\n========================================\n";
    std::cout << "   PENDING NORMAL DELIVERIES (" << q.getSize() << ")\n";
    std::cout << "========================================\n";
    std::cout << "Pos  Tracking ID   Customer ID   Route                    Status\n";
    std::cout << "---  -----------   -----------   ----------------------   ----------------\n";

    int pos = 1;
    // walk via getAt so we don't need to expose the internal node pointer
    for (int i = 0; i < q.getSize(); i++)
    {
        Parcel* p = nullptr;
        q.getAt(i, p);
        if (!p) continue;
        std::cout << pos++              << "    "
                  << p->trackingId     << "   "
                  << p->customerId     << "        "
                  << p->source         << " -> "
                  << p->destination    << "   "
                  << statusToString(p->status) << "\n";
    }
    std::cout << "========================================\n";
}

#endif
