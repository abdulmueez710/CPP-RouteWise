// Team Member: Member 2 (Task ID: RW-201)


#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>

using namespace std;


template <typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& val) : data(val), next(nullptr) {}
    };

    Node* frontNode;
    Node* rearNode;
    int count;

public:
    Queue() : frontNode(nullptr), rearNode(nullptr), count(0) {}

    Queue(const Queue<T>& other) : frontNode(nullptr), rearNode(nullptr), count(0) {
        Node* cur = other.frontNode;
        while (cur != nullptr) {
            enqueue(cur->data);
            cur = cur->next;
        }
    }

    Queue<T>& operator=(const Queue<T>& other) {
        if (this == &other) {
            return *this;
        }
        clear();
        Node* cur = other.frontNode;
        while (cur != nullptr) {
            enqueue(cur->data);
            cur = cur->next;
        }
        return *this;
    }

    ~Queue() {
        clear();
    }

    void enqueue(const T& item) {
        Node* node = new Node(item);
        if (rearNode == nullptr) {
            frontNode = node;
            rearNode = node;
        }
        else {
            rearNode->next = node;
            rearNode = node;
        }
        count++;
    }

    bool dequeue() {
        if (frontNode == nullptr) {
            return false;
        }
        Node* victim = frontNode;
        frontNode = frontNode->next;
        if (frontNode == nullptr) {
            rearNode = nullptr;
        }
        delete victim;
        count--;
        return true;
    }

    bool dequeue(T& outItem) {
        if (frontNode == nullptr) {
            return false;
        }
        outItem = frontNode->data;
        return dequeue();
    }

    T& front() {
        return frontNode->data;
    }

    const T& front() const {
        return frontNode->data;
    }

    bool isEmpty() const {
        return count == 0;
    }

    int size() const {
        return count;
    }

    void clear() {
        Node* cur = frontNode;
        while (cur != nullptr) {
            Node* nextNode = cur->next;
            delete cur;
            cur = nextNode;
        }
        frontNode = nullptr;
        rearNode = nullptr;
        count = 0;
    }
};

#endif
