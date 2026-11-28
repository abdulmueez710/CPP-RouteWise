#pragma once
#include <string>
#include "customer.h"   
#include "Parcel.h"    
using namespace std;

// Road is the only plain struct defined here; Customer and Parcel come from teammate headers.
struct Road
{
    string source;
    string destination;
    int    distance = 0;
};

// Reads from and writes to 4 pipe-delimited text files.
// '|' separates fields so spaces in names/addresses don't break parsing.
class StorageManagement
{
public:
    void initializeFiles();

    void loadLocations(string locations[], int& count, int maxCap);
    void loadRoads    (Road**     roads,     int& count, int maxCap);
    void loadCustomers(Customer** customers, int& count, int maxCap);
    void loadParcels  (Parcel**   parcels,   int& count, int maxCap);

    void saveLocations(const string locations[], int count);
    void saveRoads    (Road**     roads,     int count);
    void saveCustomers(Customer** customers, int count);
    void saveParcels  (Parcel**   parcels,   int count);
};

