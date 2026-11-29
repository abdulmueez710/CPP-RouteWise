// Team Member: Member 2 (Task ID: RW-204)

#ifndef PRIORITY_HEAP_H
#define PRIORITY_HEAP_H

#include <iostream>
#include "DynamicArray.h"

using namespace std;

// Team Member: Member 2 (Task ID: RW-204)

template <typename T>
class PriorityHeap {
private:
    DynamicArray<T> heap;

    void siftUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (heap[index] < heap[parent]) {
                T temp = heap[index];
                heap[index] = heap[parent];
                heap[parent] = temp;
                index = parent;
            }
            else {
                break;
            }
        }
    }

    void siftDown(int index) {
        int n = heap.size();
        while (true) {
            int best = index;
            int leftIdx = 2 * index + 1;
            int rightIdx = 2 * index + 2;

            if (leftIdx < n && heap[leftIdx] < heap[best]) {
                best = leftIdx;
            }
            if (rightIdx < n && heap[rightIdx] < heap[best]) {
                best = rightIdx;
            }

            if (best == index) {
                break;
            }
            T temp = heap[index];
            heap[index] = heap[best];
            heap[best] = temp;
            index = best;
        }
    }

public:
    PriorityHeap() {}

    ~PriorityHeap() {
        clear();
    }

    void push(const T& item) {
        heap.pushBack(item);
        siftUp(heap.size() - 1);
    }

    bool pop() {
        if (heap.isEmpty()) {
            return false;
        }
        int lastIdx = heap.size() - 1;
        if (lastIdx > 0) {
            heap[0] = heap[lastIdx];
        }
        heap.popBack();
        if (!heap.isEmpty()) {
            siftDown(0);
        }
        return true;
    }

    bool pop(T& outItem) {
        if (heap.isEmpty()) {
            return false;
        }
        outItem = heap[0];
        return pop();
    }

    const T& top() const {
        return heap[0];
    }

    bool isEmpty() const {
        return heap.isEmpty();
    }

    int size() const {
        return heap.size();
    }

    void clear() {
        heap.clear();
    }
};

#endif
