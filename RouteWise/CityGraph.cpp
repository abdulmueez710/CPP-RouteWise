#include "CityGraph.h"
#include <iostream>
#include <iomanip>
using namespace std;

CityGraph::CityGraph(int maxV)
    : maxVertices(maxV), numVertices(0)
{
    locations = new string[maxVertices];

    // All list heads start null — no edges yet.
    adjList = new AdjNode*[maxVertices];
    for (int i = 0; i < maxVertices; i++)
        adjList[i] = nullptr;

    // Allocate matrix row-by-row and zero it out. 0 means no road.
    adjMatrix = new int*[maxVertices];
    for (int i = 0; i < maxVertices; i++)
    {
        adjMatrix[i] = new int[maxVertices];
        for (int j = 0; j < maxVertices; j++)
            adjMatrix[i][j] = 0;
    }
}

// Free linked list nodes first, then the head-pointer array,
// then each matrix row, then the row-pointer array, then locations.
CityGraph::~CityGraph()
{
    for (int i = 0; i < maxVertices; i++)
    {
        AdjNode* cur = adjList[i];
        while (cur != nullptr)
        {
            AdjNode* next = cur->next;
            delete cur;
            cur = next;
        }
    }
    delete[] adjList;

    for (int i = 0; i < maxVertices; i++)
        delete[] adjMatrix[i];
    delete[] adjMatrix;

    delete[] locations;
}

// Linear scan; returns -1 if not found.
int CityGraph::getLocationIndex(const string& name) const
{
    for (int i = 0; i < numVertices; i++)
        if (locations[i] == name)
            return i;
    return -1;
}

// Silently returns true if the location already exists (idempotent),
// so the restore-from-file loop doesn't need a pre-check.
bool CityGraph::addLocation(const string& name)
{
    if (numVertices >= maxVertices)
    {
        cout << "[Graph] Cannot add \"" << name
             << "\": graph is at full capacity (" << maxVertices << ").\n";
        return false;
    }
    if (getLocationIndex(name) != -1)
        return true;   // already exists

    locations[numVertices++] = name;
    return true;
}

// Writes to both representations. Checks for duplicate edges and updates
// the weight instead of inserting a second node for the same pair.
bool CityGraph::addRoad(const string& src, const string& dest, int distance)
{
    if (distance <= 0)
    {
        cout << "[Graph] Invalid distance " << distance
             << ". Must be a positive integer.\n";
        return false;
    }

    int u = getLocationIndex(src);
    int v = getLocationIndex(dest);

    if (u == -1)
    {
        cout << "[Graph] Location \"" << src  << "\" not found.\n";
        return false;
    }
    if (v == -1)
    {
        cout << "[Graph] Location \"" << dest << "\" not found.\n";
        return false;
    }

    // Matrix is symmetric for undirected graph.
    adjMatrix[u][v] = distance;
    adjMatrix[v][u] = distance;

    // u -> v direction
    {
        AdjNode* cur = adjList[u];
        bool updated = false;
        while (cur != nullptr)
        {
            if (cur->destIndex == v)
            {
                cur->weight = distance;   // update existing edge
                updated = true;
                break;
            }
            cur = cur->next;
        }
        if (!updated)
        {
            AdjNode* node   = new AdjNode();
            node->destIndex = v;
            node->weight    = distance;
            node->next      = adjList[u];   // prepend — O(1)
            adjList[u]      = node;
        }
    }

    // v -> u direction
    {
        AdjNode* cur = adjList[v];
        bool updated = false;
        while (cur != nullptr)
        {
            if (cur->destIndex == u)
            {
                cur->weight = distance;
                updated = true;
                break;
            }
            cur = cur->next;
        }
        if (!updated)
        {
            AdjNode* node   = new AdjNode();
            node->destIndex = u;
            node->weight    = distance;
            node->next      = adjList[v];
            adjList[v]      = node;
        }
    }

    return true;
}

void CityGraph::displayAdjacencyList() const
{
    cout << "\n--- Adjacency List ---\n";
    if (numVertices == 0)
    {
        cout << "  (no locations loaded)\n";
        return;
    }

    for (int i = 0; i < numVertices; i++)
    {
        cout << "  " << locations[i];
        AdjNode* cur = adjList[i];
        if (cur == nullptr)
        {
            cout << "  (no connections)\n";
            continue;
        }
        while (cur != nullptr)
        {
            cout << " -> " << locations[cur->destIndex]
                 << " (" << cur->weight << " km)";
            cur = cur->next;
        }
        cout << "\n";
    }
}

void CityGraph::displayAdjacencyMatrix() const
{
    cout << "\n--- Adjacency Matrix (0 = no direct road) ---\n";
    if (numVertices == 0)
    {
        cout << "  (no locations loaded)\n";
        return;
    }

    const int COL = 6;   // column width

    cout << setw(20) << " ";
    for (int j = 0; j < numVertices; j++)
        cout << setw(COL) << locations[j].substr(0, COL - 1);
    cout << "\n";

    cout << setw(20) << " ";
    for (int j = 0; j < numVertices; j++)
        cout << setw(COL) << "------";
    cout << "\n";

    for (int i = 0; i < numVertices; i++)
    {
        cout << left << setw(20) << locations[i].substr(0, 19) << right;
        for (int j = 0; j < numVertices; j++)
            cout << setw(COL) << adjMatrix[i][j];
        cout << "\n";
    }
}

void CityGraph::displayNetwork() const
{
    cout << "\n========================================\n";
    cout << "         CITY DELIVERY NETWORK\n";
    cout << "   Vertices: " << numVertices
         << "   |   Capacity: " << maxVertices << "\n";
    cout << "========================================\n";
    displayAdjacencyList();
    displayAdjacencyMatrix();
    cout << "========================================\n";
}

int CityGraph::getNumVertices() const
{
    return numVertices;
}

string CityGraph::getLocationName(int index) const
{
    if (index < 0 || index >= numVertices) return "";
    return locations[index];
}

AdjNode* CityGraph::getAdjListHead(int index) const
{
    if (index < 0 || index >= numVertices) return nullptr;
    return adjList[index];
}

int CityGraph::getEdgeWeight(int u, int v) const
{
    if (u < 0 || u >= numVertices || v < 0 || v >= numVertices) return 0;
    return adjMatrix[u][v];
}

