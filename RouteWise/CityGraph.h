#pragma once
#include <iostream>
#include <string>
using namespace std;

// One entry in a vertex's adjacency linked list.
struct AdjNode
{
    int      destIndex;   // index of the neighbouring vertex
    int      weight;      // road distance in km
    AdjNode* next;
};

// Undirected weighted graph using two parallel representations:
//   adjList   — linked list per vertex, good for BFS/DFS traversal
//   adjMatrix — 2D array, good for O(1) edge-weight lookup (Dijkstra/MST)
// All heap memory (nodes, arrays, matrix rows) is freed by ~CityGraph.
class CityGraph
{
private:
    int      maxVertices;
    int      numVertices;
    string*  locations;      // dynamic array of city names
    AdjNode** adjList;       // adjList[i] = head of neighbour list for vertex i
    int**    adjMatrix;      // adjMatrix[i][j] = distance, 0 if no road

public:
    CityGraph(int maxV = 50);
    ~CityGraph();

    bool addLocation(const string& name);
    bool addRoad    (const string& src, const string& dest, int distance);

    int getLocationIndex(const string& name) const;   // returns -1 if not found

    void displayAdjacencyList()   const;
    void displayAdjacencyMatrix() const;
    void displayNetwork()         const;

    // Getters for BFS / DFS / Dijkstra / MST implementations
    int      getNumVertices()              const;
    string   getLocationName(int index)    const;
    AdjNode* getAdjListHead (int index)    const;
    int      getEdgeWeight  (int u, int v) const;
};

