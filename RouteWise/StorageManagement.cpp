#include "StorageManagement.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

// Strips trailing '\r' so files saved on Windows parse correctly on any platform.
static bool safeGetline(istream& in, string& out)
{
    if (!getline(in, out)) return false;
    if (!out.empty() && out.back() == '\r')
        out.pop_back();
    return true;
}

// Creates any of the 4 data files that don't exist yet.
// Opening with ifstream to check existence, ofstream to create.
void StorageManagement::initializeFiles()
{
    const char* files[] = {
        "locations.txt",
        "roads.txt",
        "customers.txt",
        "parcels.txt"
    };

    for (int i = 0; i < 4; i++)
    {
        ifstream check(files[i]);
        if (!check.is_open())
        {
            ofstream create(files[i]);
            if (create.is_open())
                cout << "[Storage] Created missing file: " << files[i] << "\n";
            else
                cout << "[Storage] WARNING: Could not create " << files[i] << "\n";
        }
        else
        {
            check.close();
        }
    }
}

// File format: one city name per line.
void StorageManagement::loadLocations(string locations[], int& count, int maxCap)
{
    count = 0;
    ifstream file("locations.txt");
    if (!file.is_open())
    {
        cout << "[Storage] Could not open locations.txt\n";
        return;
    }

    string line;
    while (count < maxCap && safeGetline(file, line))
    {
        if (!line.empty())
            locations[count++] = line;
    }
    file.close();
}

// File format: source|destination|distance
void StorageManagement::loadRoads(Road** roads, int& count, int maxCap)
{
    count = 0;
    ifstream file("roads.txt");
    if (!file.is_open())
    {
        cout << "[Storage] Could not open roads.txt\n";
        return;
    }

    string line;
    while (count < maxCap && safeGetline(file, line))
    {
        if (line.empty()) continue;

        stringstream ss(line);
        string src, dst, distStr;

        if (!getline(ss, src,     '|')) continue;
        if (!getline(ss, dst,     '|')) continue;
        if (!getline(ss, distStr, '|')) continue;

        Road* r       = new Road();
        r->source      = src;
        r->destination = dst;
        r->distance    = stoi(distStr);

        roads[count++] = r;
    }
    file.close();
}

// File format: id|name|phone|address
void StorageManagement::loadCustomers(Customer** customers, int& count, int maxCap)
{
    count = 0;
    ifstream file("customers.txt");
    if (!file.is_open())
    {
        cout << "[Storage] Could not open customers.txt\n";
        return;
    }

    string line;
    while (count < maxCap && safeGetline(file, line))
    {
        if (line.empty()) continue;

        stringstream ss(line);
        string idStr, name, phone, address;

        if (!getline(ss, idStr,   '|')) continue;
        if (!getline(ss, name,    '|')) continue;
        if (!getline(ss, phone,   '|')) continue;
        if (!getline(ss, address, '|')) continue;

        customers[count++] = new Customer(stoi(idStr), name, phone, address);
    }
    file.close();
}

// File format: trackingId|customerId|source|destination|weight|priority|status
void StorageManagement::loadParcels(Parcel** parcels, int& count, int maxCap)
{
    count = 0;
    ifstream file("parcels.txt");
    if (!file.is_open())
    {
        cout << "[Storage] Could not open parcels.txt\n";
        return;
    }

    string line;
    while (count < maxCap && safeGetline(file, line))
    {
        if (line.empty()) continue;

        stringstream ss(line);
        string tidStr, cidStr, src, dst, weightStr, priorityStr, statusStr;

        if (!getline(ss, tidStr,      '|')) continue;
        if (!getline(ss, cidStr,      '|')) continue;
        if (!getline(ss, src,         '|')) continue;
        if (!getline(ss, dst,         '|')) continue;
        if (!getline(ss, weightStr,   '|')) continue;
        if (!getline(ss, priorityStr, '|')) continue;
        if (!getline(ss, statusStr,   '|')) continue;

        parcels[count++] = new Parcel(stoi(tidStr), stoi(cidStr), src, dst,
                                      stod(weightStr), stoi(priorityStr), stoi(statusStr));
    }
    file.close();
}

void StorageManagement::saveLocations(const string locations[], int count)
{
    ofstream file("locations.txt");
    if (!file.is_open())
    {
        cout << "[Storage] Could not write locations.txt\n";
        return;
    }

    for (int i = 0; i < count; i++)
        file << locations[i] << "\n";

    file.close();
}

void StorageManagement::saveRoads(Road** roads, int count)
{
    ofstream file("roads.txt");
    if (!file.is_open())
    {
        cout << "[Storage] Could not write roads.txt\n";
        return;
    }

    for (int i = 0; i < count; i++)
    {
        file << roads[i]->source      << "|"
             << roads[i]->destination << "|"
             << roads[i]->distance    << "\n";
    }
    file.close();
}

void StorageManagement::saveCustomers(Customer** customers, int count)
{
    ofstream file("customers.txt");
    if (!file.is_open())
    {
        cout << "[Storage] Could not write customers.txt\n";
        return;
    }

    for (int i = 0; i < count; i++)
    {
        file << customers[i]->id      << "|"
             << customers[i]->name    << "|"
             << customers[i]->phone   << "|"
             << customers[i]->address << "\n";
    }
    file.close();
}

void StorageManagement::saveParcels(Parcel** parcels, int count)
{
    ofstream file("parcels.txt");
    if (!file.is_open())
    {
        cout << "[Storage] Could not write parcels.txt\n";
        return;
    }

    for (int i = 0; i < count; i++)
    {
        file << parcels[i]->trackingId  << "|"
             << parcels[i]->customerId  << "|"
             << parcels[i]->source      << "|"
             << parcels[i]->destination << "|"
             << parcels[i]->weight      << "|"
             << parcels[i]->priority    << "|"
             << parcels[i]->status      << "\n";
    }
    file.close();
}

