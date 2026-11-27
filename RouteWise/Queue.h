#ifndef QUEUE_H
#define QUEUE_H
// Queue.h - FIFO queue of ints built from singly linked nodes (head = front, tail = rear).
// Used for the normal-delivery queue (tracking IDs) and for the BFS frontier (vertex indexes).

class Queue
{
public:
    struct Node
    {
        int data;
        Node *next;
        Node(int d);
        ~Node();
    };

private:
    Node *head;
    Node *tail;
    int count;

public:
    Queue();
    ~Queue();
    Queue(const Queue &) = delete;
    Queue &operator=(const Queue &) = delete;

    void enqueue(int value);      // add at the rear
    void enqueueFront(int value); // add at the front (only used by undo)
    bool dequeue(int &out);       // remove from the front; false if empty
    bool peek(int &out) const;
    bool isEmpty() const;
    int size() const;
    bool contains(int value) const;
    bool removeValue(int value);           // remove first node holding 'value' (undo of "add request")
    bool getAt(int index, int &out) const; // 0 = front, no removal
    void display() const;
    void clear();
};

#endif