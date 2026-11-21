#include "StorageManagement.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

//  Helper: getline wrapper that also strips a trailing '\r'
//  so the code works on both Windows (CRLF) and Unix (LF).
static bool safeGetline(istream& in, string& out)
{
    if (!getline(in, out)) return false;
    if (!out.empty() && out.back() == '\r')
        out.pop_back();
    return true;
}

//  initializeFiles
//  Creates any missing .txt files so the rest of the program
//  can always assume the files exist.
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
        // Try opening for reading — if it fails the file is absent
        ifstream check(files[i]);
        if (!check.is_open())
        {
            // Create an empty file
            ofstream create(files[i]);
            if (create.is_open())
            {
                cout << "[Storage] Created missing file: " << files[i] << "\n";
                create.close();
            }
            else
            {
                cout << "[Storage] WARNING: Could not create " << files[i] << "\n";
            }
        }
        else
        {
            check.close();
        }
    }
}

//  loadLocations
//  File format (one city name per line):
//      Lahore
//      Karachi
//      Islamabad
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

//  loadRoads
//  File format (fields separated by '|'):
//      source|destination|distance
//  Example:
//      Lahore|Karachi|1200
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

        Road* r    = new Road();
        r->source      = src;
        r->destination = dst;
        r->distance    = stoi(distStr);

        roads[count++] = r;
    }
    file.close();
}

//  loadCustomers
//  File format (fields separated by '|'):
//      customerID|name|phone|address
//  Example:
//      C001|Ali Hassan|03001234567|House 5 Main Blvd Lahore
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
        string id, name, phone, address;

        if (!getline(ss, id,      '|')) continue;
        if (!getline(ss, name,    '|')) continue;
        if (!getline(ss, phone,   '|')) continue;
        if (!getline(ss, address, '|')) continue;

        Customer* c   = new Customer();
        c->customerID = id;
        c->name       = name;
        c->phone      = phone;
        c->address    = address;

        customers[count++] = c;
    }
    file.close();
}

//  loadParcels
//  File format (fields separated by '|'):
//      trackingID|customerID|source|destination|status|weight|priority
//  Example:
//      P001|C001|Lahore|Karachi|Pending|2.5|1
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
        string tid, cid, src, dst, status, weightStr, priorityStr;

        if (!getline(ss, tid,         '|')) continue;
        if (!getline(ss, cid,         '|')) continue;
        if (!getline(ss, src,         '|')) continue;
        if (!getline(ss, dst,         '|')) continue;
        if (!getline(ss, status,      '|')) continue;
        if (!getline(ss, weightStr,   '|')) continue;
        if (!getline(ss, priorityStr, '|')) continue;

        Parcel* p       = new Parcel();
        p->trackingID   = tid;
        p->customerID   = cid;
        p->source       = src;
        p->destination  = dst;
        p->status       = status;
        p->weight       = stod(weightStr);
        p->priority     = stoi(priorityStr);

        parcels[count++] = p;
    }
    file.close();
}

//  saveLocations — overwrites locations.txt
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

//  saveRoads — overwrites roads.txt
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

//  saveCustomers — overwrites customers.txt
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
        file << customers[i]->customerID << "|"
             << customers[i]->name       << "|"
             << customers[i]->phone      << "|"
             << customers[i]->address    << "\n";
    }
    file.close();
}

//  saveParcels — overwrites parcels.txt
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
        file << parcels[i]->trackingID   << "|"
             << parcels[i]->customerID   << "|"
             << parcels[i]->source       << "|"
             << parcels[i]->destination  << "|"
             << parcels[i]->status       << "|"
             << parcels[i]->weight       << "|"
             << parcels[i]->priority     << "\n";
    }
    file.close();
}
