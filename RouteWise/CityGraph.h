#pragma once
#include <iostream>
#include <string>
using namespace std;

// ============================================================
//  AdjNode — one entry in a vertex's adjacency linked list
// ============================================================
struct AdjNode
{
    int      destIndex;   // index of the neighbouring vertex
    int      weight;      // road distance in km
    AdjNode* next;        // next neighbour in the list
};

// ============================================================
//  CityGraph — undirected weighted graph (RW-401)
//
//  Dual representation:
//    1. Adjacency List  — array of AdjNode* linked-list heads
//    2. Adjacency Matrix — dynamic 2D int** (0 = no road)
//
//  Memory ownership:
//    All AdjNode objects, the locations array, adjList array,
//    and adjMatrix rows are heap-allocated and freed by ~CityGraph.
// ============================================================
class CityGraph
{
private:
    int      maxVertices;    // capacity set at construction
    int      numVertices;    // how many locations are currently stored
    string*  locations;      // dynamic array of vertex (city) names
    AdjNode** adjList;       // adjList[i] = head of neighbour list for vertex i
    int**    adjMatrix;      // adjMatrix[i][j] = distance, 0 if no direct road

public:
    // ---- lifecycle ----
    CityGraph(int maxV = 50);
    ~CityGraph();

    // ---- graph construction ----
    bool addLocation(const string& name);
    bool addRoad    (const string& src, const string& dest, int distance);

    // ---- lookup ----
    int    getLocationIndex(const string& name) const;   // -1 if not found

    // ---- display ----
    void displayAdjacencyList()   const;
    void displayAdjacencyMatrix() const;
    void displayNetwork()         const;   // prints both representations

    // ---- getters (for BFS / DFS / Dijkstra / MST teammates) ----
    int      getNumVertices()             const;
    string   getLocationName(int index)   const;
    AdjNode* getAdjListHead (int index)   const;
    int      getEdgeWeight  (int u, int v) const;
};
