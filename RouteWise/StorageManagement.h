#pragma once
#include <string>
#include "customer.h"   // struct Customer (teammate implementation)
#include "Parcel.h"     // struct Parcel   (teammate implementation)
using namespace std;

// Road — the only plain-data type owned by StorageManagement.
// Customer and Parcel are now defined in their own teammate headers above.
struct Road
{
    string source;
    string destination;
    int    distance;
};

//  Manages four text files: locations.txt | roads.txt | customers.txt | parcels.txt
//  All fields are separated by '|' so spaces in values are safe.

class StorageManagement
{
public:
    // File initialization
    void initializeFiles();

    // Load functions
    // locations are plain strings
    void loadLocations(string locations[], int& count, int maxCap);

    // roads: caller passes pointer-array; each slot filled with new Road()
    void loadRoads(Road** roads, int& count, int maxCap);

    // customers / parcels: load/save stubs — teammate implementations
    // will fill these in using their own Customer / Parcel constructors.
    void loadCustomers(Customer** customers, int& count, int maxCap);
    void loadParcels  (Parcel**   parcels,   int& count, int maxCap);

    // Save functions
    void saveLocations(const string locations[], int count);
    void saveRoads    (Road**     roads,     int count);
    void saveCustomers(Customer** customers, int count);
    void saveParcels  (Parcel**   parcels,   int count);
};

