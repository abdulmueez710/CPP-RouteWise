#ifndef LINKEDLIST_H
#define LINKEDLIST_H
// LinkedList.h - singly linked list of completed deliveries (the delivery history).
#include "Records.h"

class LinkedList
{
public:
    struct Node
    {
        DeliveryRecord data;
        Node *next;
        Node(const DeliveryRecord &d);
        ~Node();
    };

private:
    Node *head;
    Node *tail;
    int count;

public:
    LinkedList();
    ~LinkedList();
    LinkedList(const LinkedList &) = delete;
    LinkedList &operator=(const LinkedList &) = delete;

    void addLast(const DeliveryRecord &rec);            // oldest first
    const DeliveryRecord *search(int trackingId) const; // nullptr if absent
    bool removeByTracking(int trackingId);              // used by undo of "mark delivered"
    bool getAt(int index, DeliveryRecord &out) const;
    int size() const;
    bool isEmpty() const;

    static void printHeader();
    static void printRecord(const DeliveryRecord &r);
    void display() const;
    void clear();
};

#endif