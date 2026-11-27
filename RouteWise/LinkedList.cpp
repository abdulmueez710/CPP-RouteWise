// LinkedList.cpp - definitions of the delivery-history linked list.
#include "LinkedList.h"
#include "MemTracker.h"
#include <iostream>
#include <iomanip>
#include <string>

LinkedList::Node::Node(const DeliveryRecord &d) : data(d), next(nullptr) { g_liveHistoryNodes++; }
LinkedList::Node::~Node() { g_liveHistoryNodes--; }

LinkedList::LinkedList() : head(nullptr), tail(nullptr), count(0) {}

LinkedList::~LinkedList() { clear(); }

void LinkedList::addLast(const DeliveryRecord &rec)
{
    Node *n = new Node(rec);
    if (tail)
        tail->next = n;
    else
        head = n;
    tail = n;
    count++;
}

const DeliveryRecord *LinkedList::search(int trackingId) const
{
    for (Node *p = head; p; p = p->next)
        if (p->data.trackingId == trackingId)
            return &p->data;
    return nullptr;
}

bool LinkedList::removeByTracking(int trackingId)
{
    Node *prev = nullptr;
    Node *cur = head;
    while (cur && cur->data.trackingId != trackingId)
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

bool LinkedList::getAt(int index, DeliveryRecord &out) const
{
    if (index < 0 || index >= count)
        return false;
    Node *p = head;
    for (int i = 0; i < index; i++)
        p = p->next;
    out = p->data;
    return true;
}

int LinkedList::size() const { return count; }

bool LinkedList::isEmpty() const { return head == nullptr; }

void LinkedList::printHeader()
{
    std::cout << std::left << std::setw(5) << "No" << std::setw(10) << "Tracking"
              << std::setw(20) << "Customer" << std::setw(18) << "Source"
              << std::setw(18) << "Destination" << std::setw(9) << "Weight"
              << "Delivered At\n";
    std::cout << std::string(92, '-') << "\n";
}

void LinkedList::printRecord(const DeliveryRecord &r)
{
    std::cout << std::left << std::setw(5) << r.completionNo << std::setw(10) << r.trackingId
              << std::setw(20) << r.customerName << std::setw(18) << r.source
              << std::setw(18) << r.destination << std::setw(9) << r.weight
              << r.deliveredAt << "\n";
}

void LinkedList::display() const
{
    if (!head)
    {
        std::cout << "  No completed deliveries yet.\n";
        return;
    }
    printHeader();
    for (Node *p = head; p; p = p->next)
        printRecord(p->data);
}

void LinkedList::clear()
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