// Queue.cpp - definitions of the linked FIFO queue.
#include "Queue.h"
#include "MemTracker.h"
#include <iostream>

Queue::Node::Node(int d) : data(d), next(nullptr) { g_liveLinearNodes++; }
Queue::Node::~Node() { g_liveLinearNodes--; }

Queue::Queue() : head(nullptr), tail(nullptr), count(0) {}

Queue::~Queue() { clear(); }

void Queue::enqueue(int value)
{
    Node *n = new Node(value);
    if (tail)
        tail->next = n;
    else
        head = n;
    tail = n;
    count++;
}

void Queue::enqueueFront(int value)
{
    Node *n = new Node(value);
    n->next = head;
    head = n;
    if (!tail)
        tail = n;
    count++;
}

bool Queue::dequeue(int &out)
{
    if (!head)
        return false;
    Node *t = head;
    out = t->data;
    head = head->next;
    if (!head)
        tail = nullptr;
    delete t;
    count--;
    return true;
}

bool Queue::peek(int &out) const
{
    if (!head)
        return false;
    out = head->data;
    return true;
}

bool Queue::isEmpty() const { return head == nullptr; }

int Queue::size() const { return count; }

bool Queue::contains(int value) const
{
    for (Node *p = head; p; p = p->next)
        if (p->data == value)
            return true;
    return false;
}

bool Queue::removeValue(int value)
{
    Node *prev = nullptr;
    Node *cur = head;
    while (cur && cur->data != value)
    {
        prev = cur;
        cur = cur->next;
    }
    if (!cur)
        return false;
    if (prev)
        prev->next = cur->next;
    else
        head = cur->next;
    if (cur == tail)
        tail = prev;
    delete cur;
    count--;
    return true;
}

bool Queue::getAt(int index, int &out) const
{
    if (index < 0 || index >= count)
        return false;
    Node *p = head;
    for (int i = 0; i < index; i++)
        p = p->next;
    out = p->data;
    return true;
}

void Queue::display() const
{
    if (!head)
    {
        std::cout << "  (queue is empty)\n";
        return;
    }
    std::cout << "  FRONT -> ";
    for (Node *p = head; p; p = p->next)
        std::cout << p->data << " -> ";
    std::cout << "REAR\n";
}

void Queue::clear()
{
    while (head)
    {
        Node *t = head;
        head = head->next;
        delete t;
    }
    tail = nullptr;
    count = 0;
}