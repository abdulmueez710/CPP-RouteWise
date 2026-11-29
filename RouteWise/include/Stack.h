#pragma once
// Team Member: Member 2 (Task ID: RW-203)

#ifndef STACK_H
#define STACK_H

#include <iostream>

using namespace std;

// Team Member: Member 2 (Task ID: RW-203)

template <typename T>
class Stack {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& val, Node* nextNode) : data(val), next(nextNode) {}
    };

    Node* topNode;
    int count;

public:
    Stack() : topNode(nullptr), count(0) {}

    Stack(const Stack<T>& other) : topNode(nullptr), count(0) {
        if (other.topNode == nullptr) {
            return;
        }
        // Preserve exact stack order when deep copying
        Stack<T> temp;
        Node* cur = other.topNode;
        while (cur != nullptr) {
            temp.push(cur->data);
            cur = cur->next;
        }
        while (!temp.isEmpty()) {
            T val;
            temp.pop(val);
            push(val);
        }
    }

    Stack<T>& operator=(const Stack<T>& other) {
        if (this == &other) {
            return *this;
        }
        clear();
        if (other.topNode == nullptr) {
            return *this;
        }
        Stack<T> temp;
        Node* cur = other.topNode;
        while (cur != nullptr) {
            temp.push(cur->data);
            cur = cur->next;
        }
        while (!temp.isEmpty()) {
            T val;
            temp.pop(val);
            push(val);
        }
        return *this;
    }

    ~Stack() {
        clear();
    }

    void push(const T& item) {
        topNode = new Node(item, topNode);
        count++;
    }

    bool pop() {
        if (topNode == nullptr) {
            return false;
        }
        Node* victim = topNode;
        topNode = topNode->next;
        delete victim;
        count--;
        return true;
    }

    bool pop(T& outItem) {
        if (topNode == nullptr) {
            return false;
        }
        outItem = topNode->data;
        return pop();
    }

    T& top() {
        return topNode->data;
    }

    const T& top() const {
        return topNode->data;
    }

    bool isEmpty() const {
        return count == 0;
    }

    int size() const {
        return count;
    }

    void clear() {
        Node* cur = topNode;
        while (cur != nullptr) {
            Node* nextNode = cur->next;
            delete cur;
            cur = nextNode;
        }
        topNode = nullptr;
        count = 0;
    }
};

#endif
