// Team Member: Member 1 (Task ID: RW-501)
// Responsibility: Open-addressing Hash Table with linear probing for O(1) Parcel lookup
// Integrated In: RouteWiseSystem, main.cpp

#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <iostream>
#include <iomanip>
#include "Models.h"

using namespace std;

enum SlotState {
    SLOT_EMPTY = 0,
    SLOT_OCCUPIED,
    SLOT_DELETED
};

struct HashEntry {
    int key;
    Parcel* value;
    SlotState state;

    HashEntry() : key(0), value(nullptr), state(SLOT_EMPTY) {}
};

// Team Member: Member 1 (Task ID: RW-501)
// Responsibility: Linear-probing hash table indexing Parcel* by parcelId
// Integrated In: RouteWiseSystem
class HashTable {
private:
    HashEntry* table;
    int capacity;
    int count;
    int deletedCount;
    int totalCollisions;

    int hashKey(int key) const;
    bool isPrime(int n) const;
    int nextPrime(int n) const;
    void rehash(int newCapacity);

public:
    HashTable(int initialCapacity = 31);
    HashTable(const HashTable& other);
    HashTable& operator=(const HashTable& other);
    ~HashTable();

    bool insert(int parcelId, Parcel* parcel);
    Parcel* search(int parcelId) const;
    Parcel* searchWithProbes(int parcelId, int& probesOut) const;
    bool remove(int parcelId);
    void clear();

    int size() const;
    int getCapacity() const;
    int getDeletedCount() const;
    int getTotalCollisions() const;
    double getLoadFactor() const;

    void displayStats() const;
    void displayTable() const;
};

#endif
