// Team Member: Member 1 (Task ID: RW-501)
// Responsibility: Implementation of probing HashTable with dynamic rehashing
// Integrated In: RouteWiseSystem

#include "../include/HashTable.h"

using namespace std;

HashTable::HashTable(int initialCapacity) {
    int safeCap = (initialCapacity >= 7) ? initialCapacity : 31;
    capacity = nextPrime(safeCap);
    count = 0;
    deletedCount = 0;
    totalCollisions = 0;
    table = new HashEntry[capacity];
}

HashTable::HashTable(const HashTable& other) {
    capacity = other.capacity;
    count = other.count;
    deletedCount = other.deletedCount;
    totalCollisions = other.totalCollisions;
    table = new HashEntry[capacity];
    for (int i = 0; i < capacity; i++) {
        table[i] = other.table[i];
    }
}

HashTable& HashTable::operator=(const HashTable& other) {
    if (this == &other) {
        return *this;
    }
    HashEntry* nextTable = new HashEntry[other.capacity];
    for (int i = 0; i < other.capacity; i++) {
        nextTable[i] = other.table[i];
    }
    delete[] table;
    table = nextTable;
    capacity = other.capacity;
    count = other.count;
    deletedCount = other.deletedCount;
    totalCollisions = other.totalCollisions;
    return *this;
}

HashTable::~HashTable() {
    delete[] table;
    table = nullptr;
    capacity = 0;
    count = 0;
    deletedCount = 0;
}

int HashTable::hashKey(int key) const {
    int nonNeg = (key < 0) ? -key : key;
    return nonNeg % capacity;
}

bool HashTable::isPrime(int n) const {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }
    return true;
}

int HashTable::nextPrime(int n) const {
    int candidate = (n <= 2) ? 2 : n;
    while (!isPrime(candidate)) {
        candidate++;
    }
    return candidate;
}

void HashTable::rehash(int newCapacity) {
    int oldCapacity = capacity;
    HashEntry* oldTable = table;

    capacity = nextPrime(newCapacity);
    table = new HashEntry[capacity];
    count = 0;
    deletedCount = 0;

    for (int i = 0; i < oldCapacity; i++) {
        if (oldTable[i].state == SLOT_OCCUPIED) {
            insert(oldTable[i].key, oldTable[i].value);
        }
    }
    delete[] oldTable;
}

// Team Member: Member 1 (Task ID: RW-501)
// Responsibility: Insert/update Parcel* using linear probing & auto-rehash at 0.70 load
// Integrated In: RouteWiseSystem::addAndScheduleParcel, RouteWiseSystem::loadAllData
bool HashTable::insert(int parcelId, Parcel* parcel) {
    if ((count + deletedCount + 1) * 10 >= capacity * 7) {
        rehash(capacity * 2);
    }

    int startIdx = hashKey(parcelId);
    int firstDeletedIdx = -1;

    for (int step = 0; step < capacity; step++) {
        int idx = (startIdx + step) % capacity;

        if (table[idx].state == SLOT_OCCUPIED) {
            if (table[idx].key == parcelId) {
                table[idx].value = parcel;
                return false;
            }
            totalCollisions++;
        }
        else if (table[idx].state == SLOT_DELETED) {
            if (firstDeletedIdx == -1) {
                firstDeletedIdx = idx;
            }
        }
        else {
            int targetIdx = (firstDeletedIdx != -1) ? firstDeletedIdx : idx;
            if (table[targetIdx].state == SLOT_DELETED) {
                deletedCount--;
            }
            table[targetIdx].key = parcelId;
            table[targetIdx].value = parcel;
            table[targetIdx].state = SLOT_OCCUPIED;
            count++;
            return true;
        }
    }

    if (firstDeletedIdx != -1) {
        deletedCount--;
        table[firstDeletedIdx].key = parcelId;
        table[firstDeletedIdx].value = parcel;
        table[firstDeletedIdx].state = SLOT_OCCUPIED;
        count++;
        return true;
    }
    return false;
}

Parcel* HashTable::search(int parcelId) const {
    int unusedProbes = 0;
    return searchWithProbes(parcelId, unusedProbes);
}

Parcel* HashTable::searchWithProbes(int parcelId, int& probesOut) const {
    probesOut = 0;
    if (capacity <= 0) {
        return nullptr;
    }

    int startIdx = hashKey(parcelId);
    for (int step = 0; step < capacity; step++) {
        int idx = (startIdx + step) % capacity;
        probesOut++;

        if (table[idx].state == SLOT_EMPTY) {
            return nullptr;
        }
        if (table[idx].state == SLOT_OCCUPIED && table[idx].key == parcelId) {
            return table[idx].value;
        }
    }
    return nullptr;
}

bool HashTable::remove(int parcelId) {
    int startIdx = hashKey(parcelId);
    for (int step = 0; step < capacity; step++) {
        int idx = (startIdx + step) % capacity;

        if (table[idx].state == SLOT_EMPTY) {
            return false;
        }
        if (table[idx].state == SLOT_OCCUPIED && table[idx].key == parcelId) {
            table[idx].state = SLOT_DELETED;
            table[idx].value = nullptr;
            count--;
            deletedCount++;
            return true;
        }
    }
    return false;
}

void HashTable::clear() {
    for (int i = 0; i < capacity; i++) {
        table[i].key = 0;
        table[i].value = nullptr;
        table[i].state = SLOT_EMPTY;
    }
    count = 0;
    deletedCount = 0;
    totalCollisions = 0;
}

int HashTable::size() const {
    return count;
}

int HashTable::getCapacity() const {
    return capacity;
}

int HashTable::getDeletedCount() const {
    return deletedCount;
}

int HashTable::getTotalCollisions() const {
    return totalCollisions;
}

double HashTable::getLoadFactor() const {
    if (capacity == 0) return 0.0;
    return static_cast<double>(count) / static_cast<double>(capacity);
}

void HashTable::displayStats() const {
    cout << "  Hash Table Capacity   : " << capacity << " buckets (prime)" << endl;
    cout << "  Occupied Entries      : " << count << endl;
    cout << "  Tombstone (Deleted)   : " << deletedCount << endl;
    cout << "  Load Factor           : " << fixed << setprecision(3) << getLoadFactor() << endl;
    cout << "  Cumulative Collisions : " << totalCollisions << endl;
}

void HashTable::displayTable() const {
    cout << "  --- Active Hash Table Slots ---" << endl;
    cout << "  " << left << setw(8) << "Bucket" << setw(12) << "ParcelID" << "Status" << endl;
    for (int i = 0; i < capacity; i++) {
        if (table[i].state == SLOT_OCCUPIED && table[i].value != nullptr) {
            cout << "  " << left << setw(8) << i
                << setw(12) << table[i].key
                << table[i].value->status << endl;
        }
    }
}
