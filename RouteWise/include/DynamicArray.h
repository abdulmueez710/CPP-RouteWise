// =========================================================
// Team Member: Member 1 (Task ID: RW-101)
// Responsibility: Templated DynamicArray<T> container with automatic resizing
// Integrated In: PriorityHeap.h, CityGraph.h, RouteWiseSystem.h
// =========================================================

#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <iostream>

using namespace std;

// =========================================================
// Team Member: Member 1 (Task ID: RW-101)
// Responsibility: Generic dynamic contiguous array replacing STL vector
// Integrated In: PriorityHeap, CityGraph, ParcelTrees, RouteWiseSystem
// =========================================================
template <typename T>
class DynamicArray {
private:
    T* data;
    int count;
    int cap;

    void grow(int newCap) {
        if (newCap <= cap) {
            return;
        }
        T* nextBuffer = new T[newCap];
        for (int i = 0; i < count; i++) {
            nextBuffer[i] = data[i];
        }
        delete[] data;
        data = nextBuffer;
        cap = newCap;
    }

public:
    DynamicArray(int initialCapacity = 8) {
        cap = (initialCapacity > 0) ? initialCapacity : 4;
        count = 0;
        data = new T[cap];
    }

    DynamicArray(const DynamicArray<T>& other) {
        cap = (other.cap > 0) ? other.cap : 4;
        count = other.count;
        data = new T[cap];
        for (int i = 0; i < count; i++) {
            data[i] = other.data[i];
        }
    }

    DynamicArray<T>& operator=(const DynamicArray<T>& other) {
        if (this == &other) {
            return *this;
        }
        T* nextBuffer = new T[(other.cap > 0) ? other.cap : 4];
        for (int i = 0; i < other.count; i++) {
            nextBuffer[i] = other.data[i];
        }
        delete[] data;
        data = nextBuffer;
        cap = (other.cap > 0) ? other.cap : 4;
        count = other.count;
        return *this;
    }

    ~DynamicArray() {
        delete[] data;
        data = nullptr;
        count = 0;
        cap = 0;
    }

    void pushBack(const T& item) {
        if (count >= cap) {
            int nextCap = (cap > 0) ? (cap * 2) : 4;
            grow(nextCap);
        }
        data[count++] = item;
    }

    void popBack() {
        if (count > 0) {
            count--;
        }
    }

    bool removeAt(int index) {
        if (index < 0 || index >= count) {
            return false;
        }
        for (int i = index; i < count - 1; i++) {
            data[i] = data[i + 1];
        }
        count--;
        return true;
    }

    T& get(int index) {
        return data[index];
    }

    const T& get(int index) const {
        return data[index];
    }

    T& operator[](int index) {
        return data[index];
    }

    const T& operator[](int index) const {
        return data[index];
    }

    void set(int index, const T& value) {
        if (index >= 0 && index < count) {
            data[index] = value;
        }
    }

    void resize(int newCount, const T& defaultValue = T()) {
        if (newCount < 0) {
            return;
        }
        if (newCount > cap) {
            int nextCap = cap;
            while (nextCap < newCount) {
                nextCap = (nextCap > 0) ? (nextCap * 2) : 4;
            }
            grow(nextCap);
        }
        for (int i = count; i < newCount; i++) {
            data[i] = defaultValue;
        }
        count = newCount;
    }

    int size() const {
        return count;
    }

    int capacity() const {
        return cap;
    }

    bool isEmpty() const {
        return count == 0;
    }

    void clear() {
        count = 0;
    }
};

#endif
