// Team Member: Member 2 (Task ID: RW-202)

#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <iostream>

using namespace std;

template <typename T>
class LinkedList {
public:
    struct Node {
        T data;
        Node* next;
        Node(const T& val) : data(val), next(nullptr) {}
    };

private:
    Node* head;
    Node* tail;
    int count;

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}

    LinkedList(const LinkedList<T>& other) : head(nullptr), tail(nullptr), count(0) {
        Node* cur = other.head;
        while (cur != nullptr) {
            pushBack(cur->data);
            cur = cur->next;
        }
    }

    LinkedList<T>& operator=(const LinkedList<T>& other) {
        if (this == &other) {
            return *this;
        }
        clear();
        Node* cur = other.head;
        while (cur != nullptr) {
            pushBack(cur->data);
            cur = cur->next;
        }
        return *this;
    }

    ~LinkedList() {
        clear();
    }

    void pushFront(const T& item) {
        Node* node = new Node(item);
        node->next = head;
        head = node;
        if (tail == nullptr) {
            tail = node;
        }
        count++;
    }

    void pushBack(const T& item) {
        Node* node = new Node(item);
        if (tail == nullptr) {
            head = node;
            tail = node;
        }
        else {
            tail->next = node;
            tail = node;
        }
        count++;
    }

    bool popFront() {
        if (head == nullptr) {
            return false;
        }
        Node* victim = head;
        head = head->next;
        if (head == nullptr) {
            tail = nullptr;
        }
        delete victim;
        count--;
        return true;
    }

    bool popBack() {
        if (head == nullptr) {
            return false;
        }
        if (head == tail) {
            delete head;
            head = nullptr;
            tail = nullptr;
            count = 0;
            return true;
        }
        Node* prev = head;
        while (prev->next != tail) {
            prev = prev->next;
        }
        delete tail;
        tail = prev;
        tail->next = nullptr;
        count--;
        return true;
    }

    bool removeFirstMatch(const T& item) {
        Node* cur = head;
        Node* prev = nullptr;
        while (cur != nullptr) {
            if (cur->data == item) {
                if (prev == nullptr) {
                    head = cur->next;
                }
                else {
                    prev->next = cur->next;
                }
                if (cur == tail) {
                    tail = prev;
                }
                delete cur;
                count--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    bool contains(const T& item) const {
        Node* cur = head;
        while (cur != nullptr) {
            if (cur->data == item) {
                return true;
            }
            cur = cur->next;
        }
        return false;
    }

    Node* getHead() const {
        return head;
    }

    T& getFront() {
        return head->data;
    }

    const T& getFront() const {
        return head->data;
    }

    T& getBack() {
        return tail->data;
    }

    const T& getBack() const {
        return tail->data;
    }

    int size() const {
        return count;
    }

    bool isEmpty() const {
        return count == 0;
    }

    void clear() {
        Node* cur = head;
        while (cur != nullptr) {
            Node* nextNode = cur->next;
            delete cur;
            cur = nextNode;
        }
        head = nullptr;
        tail = nullptr;
        count = 0;
    }
};

#endif
