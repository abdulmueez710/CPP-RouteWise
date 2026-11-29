// Responsibility: Central orchestrator owning Customer*/Parcel*, file I/O, stats & cleanup
// Integrated In: main.cpp


#ifndef ROUTE_WISE_SYSTEM_H
#define ROUTE_WISE_SYSTEM_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include "DynamicArray.h"
#include "Models.h"
#include "HashTable.h"
#include "DeliveryManager.h"
#include "ParcelTrees.h"
#include "CityGraph.h"

using namespace std;

// Responsibility: Single owner of Customer* & Parcel* integrating all subsystems
// Integrated In: main.cpp
class RouteWiseSystem {
private:
    DynamicArray<Customer*> customers;
    DynamicArray<Parcel*> parcels;

    CityGraph cityGraph;
    HashTable parcelTable;
    ParcelTrees parcelTrees;
    DeliveryManager deliveryManager;

    string dataDirectory;
    int nextArrivalSequence;
    int nextCustomerId;
    int nextParcelId;

    string trimString(const string& input) const;
    void splitPipeLine(const string& line, DynamicArray<string>& fields) const;
    bool fileExists(const string& path) const;
    string resolveDataDirectory() const;

    bool loadLocations(const string& path);
    bool loadRoads(const string& path);
    bool loadCustomers(const string& path);
    bool loadParcels(const string& path);

    bool saveLocations(const string& path) const;
    bool saveRoads(const string& path) const;
    bool saveCustomers(const string& path) const;
    bool saveParcels(const string& path) const;

public:
    RouteWiseSystem();
    RouteWiseSystem(const RouteWiseSystem& other) = delete;
    RouteWiseSystem& operator=(const RouteWiseSystem& other) = delete;
    ~RouteWiseSystem();

    bool loadAllData();
    bool saveAllData() const;

    Customer* findCustomerById(int customerId) const;
    Parcel* findParcelById(int parcelId) const;
    bool hasLocation(int locationId) const;

    bool customerExists(int customerId) const;
    bool parcelExists(int trackingId) const;
    bool locationExists(int locationId) const;

    // City Graph Operations (Member 4 & Member 3)
    void displayCityLocations() const;
    void displayCityNetwork() const;
    bool addCityLocation(int locationId, const string& name, const string& zone);
    bool addCityRoad(int srcId, int destId, int distance, const string& roadName);
    void runBFS(int startLocationId) const;
    void runDFS(int startLocationId) const;
    bool findShortestRoute(int srcLocationId, int destLocationId) const;
    void computeMST(int startLocationId = -1) const;

    // Customer & Parcel Operations (Member 1 & Member 3)
    bool registerCustomer(int customerId, const string& name, const string& phone,
        const string& address, int locationId);
    void displayAllCustomers() const;
    bool addAndScheduleParcel(int parcelId, int senderId, int receiverId,
        int originLocationId, int destinationLocationId,
        double weight, int priority);
    void lookupParcelHash(int parcelId) const;
    void displaySortedParcels() const;
    void searchAndCompareTrees(int parcelId) const;
    void compareTrees() const;

    // Delivery Operations (Member 2)
    void displayPendingDeliveries() const;
    void dispatchNextUrgent();
    void dispatchNextNormal();
    void displayCompletedHistory() const;
    void undoLastAction();

    // System Overview & Helpers
    void displaySystemSummary() const;
    int getSuggestedCustomerId() const;
    int getSuggestedParcelId() const;
    int getSuggestedLocationId() const;
    int getCustomerCount() const;
    int getParcelCount() const;
    string getDataDirectory() const;

    int getLocationCount() const;

};

#endif
