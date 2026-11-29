#ifndef CITY_GRAPH_H
#define CITY_GRAPH_H

#include <iostream>
#include <iomanip>
#include <string>
#include <climits>
#include "DynamicArray.h"
#include "LinkedList.h"
#include "Queue.h"
#include "Stack.h"
#include "PriorityHeap.h"

using namespace std;

struct Location
{
    int locationId;
    string name;
    string zone;

    Location() : locationId(0), name(""), zone("") {}
    Location(int id, const string &locName, const string &locZone)
        : locationId(id), name(locName), zone(locZone) {}
};

struct Edge
{
    int destIndex;
    int destLocationId;
    int distance;
    string roadName;

    Edge() : destIndex(-1), destLocationId(0), distance(0), roadName("") {}
    Edge(int dIdx, int dId, int dist, const string &road)
        : destIndex(dIdx), destLocationId(dId), distance(dist), roadName(road) {}

    bool operator==(const Edge &other) const
    {
        return destIndex == other.destIndex;
    }
};

struct DijkstraNode
{
    int vertexIndex;
    int distance;

    DijkstraNode() : vertexIndex(-1), distance(INT_MAX) {}
    DijkstraNode(int idx, int dist) : vertexIndex(idx), distance(dist) {}

    bool operator<(const DijkstraNode &other) const
    {
        return distance < other.distance;
    }
};

struct MSTEdge
{
    int fromIndex;
    int toIndex;
    int weight;
    string roadName;

    MSTEdge() : fromIndex(-1), toIndex(-1), weight(INT_MAX), roadName("") {}
    MSTEdge(int from, int to, int w, const string &road)
        : fromIndex(from), toIndex(to), weight(w), roadName(road) {}

    bool operator<(const MSTEdge &other) const
    {
        return weight < other.weight;
    }
};

class CityGraph
{
private:
    DynamicArray<Location> locations;
    DynamicArray<LinkedList<Edge>> adjList;
    int roadCount;

public:
    CityGraph();
    ~CityGraph();

    int findLocationIndex(int locationId) const;
    bool hasLocation(int locationId) const;
    const Location *getLocationById(int locationId) const;

    bool addLocation(int locationId, const string &name, const string &zone);
    bool addRoad(int srcLocationId, int destLocationId, int distance, const string &roadName);

    void displayLocationsTable() const;
    void displayNetwork() const;

    void bfsTraversal(int startLocationId) const;
    void dfsTraversal(int startLocationId) const;
    bool findShortestPath(int srcLocationId, int destLocationId, int &outDistance) const;
    void computePrimMST(int startLocationId = -1) const;

    int getLocationCount() const;
    int getRoadCount() const;
    const DynamicArray<Location> &getLocations() const;
    const DynamicArray<LinkedList<Edge>> &getAdjList() const;
    void clear();
};

#endif
