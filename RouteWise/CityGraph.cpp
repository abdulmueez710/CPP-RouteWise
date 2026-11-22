#include "CityGraph.h"
#include <iostream>
#include <iomanip>
using namespace std;

// ============================================================
//  Constructor
//  Allocates all three dynamic structures.
// ============================================================
CityGraph::CityGraph(int maxV)
    : maxVertices(maxV), numVertices(0)
{
    // Dynamic array of city names
    locations = new string[maxVertices];

    // Array of linked-list heads — all start as nullptr (no edges yet)
    adjList = new AdjNode*[maxVertices];
    for (int i = 0; i < maxVertices; i++)
        adjList[i] = nullptr;

    // 2D adjacency matrix — allocate row-by-row, zero-initialise
    adjMatrix = new int*[maxVertices];
    for (int i = 0; i < maxVertices; i++)
    {
        adjMatrix[i] = new int[maxVertices];
        for (int j = 0; j < maxVertices; j++)
            adjMatrix[i][j] = 0;
    }
}

// ============================================================
//  Destructor
//  Frees: each AdjNode list, adjList array, adjMatrix rows +
//         pointer array, and the locations array.
// ============================================================
CityGraph::~CityGraph()
{
    // Free every linked list in the adjacency list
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

    // Free every row of the matrix, then the row-pointer array
    for (int i = 0; i < maxVertices; i++)
        delete[] adjMatrix[i];
    delete[] adjMatrix;

    // Free the locations name array
    delete[] locations;
}

// ============================================================
//  getLocationIndex
//  Linear scan of the locations array.
//  Returns the vertex index, or -1 if the name is not found.
// ============================================================
int CityGraph::getLocationIndex(const string& name) const
{
    for (int i = 0; i < numVertices; i++)
        if (locations[i] == name)
            return i;
    return -1;
}

// ============================================================
//  addLocation
//  Adds a new city vertex.  Returns false if:
//    - the graph is at full capacity, or
//    - the location already exists (no duplicates).
// ============================================================
bool CityGraph::addLocation(const string& name)
{
    if (numVertices >= maxVertices)
    {
        cout << "[Graph] Cannot add \"" << name
             << "\": graph is at full capacity (" << maxVertices << ").\n";
        return false;
    }
    if (getLocationIndex(name) != -1)
    {
        // Already exists — silently succeed (idempotent)
        return true;
    }
    locations[numVertices++] = name;
    return true;
}

// ============================================================
//  addRoad  (undirected, weighted)
//  Validates: both cities must exist, distance must be > 0.
//  Prevents duplicates: if the edge already exists in the
//  adjacency list it is updated rather than duplicated.
//  Writes to BOTH the adjacency list AND the matrix.
// ============================================================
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

    // ---- Update adjacency matrix (symmetric) ----
    adjMatrix[u][v] = distance;
    adjMatrix[v][u] = distance;

    // ---- Update adjacency list (both directions) ----
    // Helper lambda-equivalent: update or prepend for one direction
    // Direction u -> v
    {
        AdjNode* cur = adjList[u];
        bool updated = false;
        while (cur != nullptr)
        {
            if (cur->destIndex == v)          // edge already exists
            {
                cur->weight = distance;       // update weight
                updated = true;
                break;
            }
            cur = cur->next;
        }
        if (!updated)
        {
            AdjNode* node  = new AdjNode();
            node->destIndex = v;
            node->weight    = distance;
            node->next      = adjList[u];     // prepend to head
            adjList[u]      = node;
        }
    }

    // Direction v -> u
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
            AdjNode* node  = new AdjNode();
            node->destIndex = u;
            node->weight    = distance;
            node->next      = adjList[v];
            adjList[v]      = node;
        }
    }

    return true;
}

// ============================================================
//  displayAdjacencyList
//  Prints each vertex and its neighbour chain.
//  Example:  Warehouse -> City Center (5 km) -> Hospital (8 km)
// ============================================================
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

// ============================================================
//  displayAdjacencyMatrix
//  Prints a compact weighted matrix.  Rows and columns are
//  labelled with truncated location names.
// ============================================================
void CityGraph::displayAdjacencyMatrix() const
{
    cout << "\n--- Adjacency Matrix (0 = no direct road) ---\n";
    if (numVertices == 0)
    {
        cout << "  (no locations loaded)\n";
        return;
    }

    const int COL = 6;   // column width for each cell

    // Header row — truncated names
    cout << setw(20) << " ";
    for (int j = 0; j < numVertices; j++)
    {
        string label = locations[j].substr(0, COL - 1);
        cout << setw(COL) << label;
    }
    cout << "\n";

    // Separator
    cout << setw(20) << " ";
    for (int j = 0; j < numVertices; j++)
        cout << setw(COL) << "------";
    cout << "\n";

    // Data rows
    for (int i = 0; i < numVertices; i++)
    {
        // Row label — left-aligned, 20 chars wide
        string rowLabel = locations[i].substr(0, 19);
        cout << left << setw(20) << rowLabel << right;
        for (int j = 0; j < numVertices; j++)
            cout << setw(COL) << adjMatrix[i][j];
        cout << "\n";
    }
}

// ============================================================
//  displayNetwork — prints both representations
// ============================================================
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

// ============================================================
//  Getters
// ============================================================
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
