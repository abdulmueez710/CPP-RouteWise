#pragma once
#include <string>
using namespace std;

// Temporary structs - will be replaced with the linked list, graphs

struct Customer
{
    string customerID;
    string name;
    string phone;
    string address;
};

struct Parcel
{
    string trackingID;
    string customerID;
    string source;
    string destination;
    string status;
    double weight;
    int    priority;
};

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

    // roads, customers, parcels: caller passes pointer-arrays;
    // each slot is filled with a 'new'-allocated object
    void loadRoads    (Road**     roads,     int& count, int maxCap);
    void loadCustomers(Customer** customers, int& count, int maxCap);
    void loadParcels  (Parcel**   parcels,   int& count, int maxCap);

    // Save functions
    void saveLocations(const string locations[], int count);
    void saveRoads    (Road**     roads,     int count);
    void saveCustomers(Customer** customers, int count);
    void saveParcels  (Parcel**   parcels,   int count);
};
