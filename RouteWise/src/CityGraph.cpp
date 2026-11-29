// =========================================================
// Team Member: Member 4 (Task ID: RW-401..403) & Member 3 (Task ID: RW-404)
// Responsibility: Graph construction, BFS/DFS traversals, Dijkstra routing, and Prim MST
// Integrated In: RouteWiseSystem
// =========================================================

#include "../include/CityGraph.h"

using namespace std;

CityGraph::CityGraph() : roadCount(0) {}

CityGraph::~CityGraph() {
    clear();
}

int CityGraph::findLocationIndex(int locationId) const {
    for (int i = 0; i < locations.size(); i++) {
        if (locations[i].locationId == locationId) {
            return i;
        }
    }
    return -1;
}

bool CityGraph::hasLocation(int locationId) const {
    return findLocationIndex(locationId) != -1;
}

const Location* CityGraph::getLocationById(int locationId) const {
    int idx = findLocationIndex(locationId);
    if (idx == -1) {
        return nullptr;
    }
    return &locations[idx];
}

// =========================================================
// Team Member: Member 4 (Task ID: RW-401)
// Responsibility: Adds a new city node and initializes its adjacency list
// Integrated In: RouteWiseSystem::loadAllData, RouteWiseSystem::addCityLocation
// =========================================================
bool CityGraph::addLocation(int locationId, const string& name, const string& zone) {
    if (locationId <= 0 || hasLocation(locationId)) {
        return false;
    }
    locations.pushBack(Location(locationId, name, zone));
    adjList.pushBack(LinkedList<Edge>());
    return true;
}

// =========================================================
// Team Member: Member 4 (Task ID: RW-401)
// Responsibility: Adds an undirected weighted road edge between two city nodes
// Integrated In: RouteWiseSystem::loadAllData, RouteWiseSystem::addCityRoad
// =========================================================
bool CityGraph::addRoad(int srcLocationId, int destLocationId, int distance, const string& roadName) {
    if (srcLocationId == destLocationId || distance <= 0) {
        return false;
    }
    int srcIdx = findLocationIndex(srcLocationId);
    int destIdx = findLocationIndex(destLocationId);
    if (srcIdx == -1 || destIdx == -1) {
        return false;
    }

    Edge forwardEdge(destIdx, destLocationId, distance, roadName);
    if (adjList[srcIdx].contains(forwardEdge)) {
        return false;
    }

    Edge reverseEdge(srcIdx, srcLocationId, distance, roadName);
    adjList[srcIdx].pushBack(forwardEdge);
    adjList[destIdx].pushBack(reverseEdge);
    roadCount++;
    return true;
}

void CityGraph::displayLocationsTable() const {
    cout << "\n  --- Registered City Locations [" << locations.size() << "] ---" << endl;
    if (locations.isEmpty()) {
        cout << "  (No locations registered)" << endl;
        return;
    }
    cout << "  " << left << setw(8) << "LocID" << setw(30) << "Name" << "Zone" << endl;
    cout << "  " << string(52, '-') << endl;
    for (int i = 0; i < locations.size(); i++) {
        cout << "  " << left
             << setw(8) << locations[i].locationId
             << setw(30) << locations[i].name
             << locations[i].zone << endl;
    }
}

void CityGraph::displayNetwork() const {
    cout << "\n  --- City Road Network (Adjacency List) ["
         << locations.size() << " Locations, " << roadCount << " Roads] ---" << endl;
    if (locations.isEmpty()) {
        cout << "  (City network is empty)" << endl;
        return;
    }
    for (int i = 0; i < locations.size(); i++) {
        cout << "  [" << locations[i].locationId << "] " << locations[i].name
             << " (" << locations[i].zone << ")" << endl;

        LinkedList<Edge>::Node* cur = adjList[i].getHead();
        if (cur == nullptr) {
            cout << "      -> (No connected roads)" << endl;
        }
        while (cur != nullptr) {
            int neighborIdx = cur->data.destIndex;
            cout << "      -> [" << cur->data.destLocationId << "] "
                 << locations[neighborIdx].name
                 << " | " << cur->data.distance << " km"
                 << " (" << cur->data.roadName << ")" << endl;
            cur = cur->next;
        }
    }
}

// =========================================================
// Team Member: Member 4 (Task ID: RW-402)
// Responsibility: Breadth-First Search (Queue<int>) showing level-by-level reachability
// Integrated In: RouteWiseSystem::runBFS
// =========================================================
void CityGraph::bfsTraversal(int startLocationId) const {
    int startIdx = findLocationIndex(startLocationId);
    if (startIdx == -1) {
        cout << "  Error: Location ID " << startLocationId << " does not exist." << endl;
        return;
    }

    int vCount = locations.size();
    DynamicArray<bool> visited;
    DynamicArray<int> hopDepth;
    visited.resize(vCount, false);
    hopDepth.resize(vCount, -1);

    Queue<int> q;
    visited[startIdx] = true;
    hopDepth[startIdx] = 0;
    q.enqueue(startIdx);

    cout << "\n  --- BFS Zone Exploration from [" << startLocationId << "] "
         << locations[startIdx].name << " ---" << endl;

    int step = 1;
    while (!q.isEmpty()) {
        int u = -1;
        q.dequeue(u);

        cout << "  " << setw(2) << step++ << ". [" << locations[u].locationId << "] "
             << left << setw(28) << locations[u].name
             << " (Zone: " << setw(10) << locations[u].zone
             << " | Hops: " << hopDepth[u] << ")" << endl;

        LinkedList<Edge>::Node* cur = adjList[u].getHead();
        while (cur != nullptr) {
            int v = cur->data.destIndex;
            if (!visited[v]) {
                visited[v] = true;
                hopDepth[v] = hopDepth[u] + 1;
                q.enqueue(v);
            }
            cur = cur->next;
        }
    }
}

// =========================================================
// Team Member: Member 4 (Task ID: RW-402)
// Responsibility: Iterative Depth-First Search (Stack<int>) for route network exploration
// Integrated In: RouteWiseSystem::runDFS
// =========================================================
void CityGraph::dfsTraversal(int startLocationId) const {
    int startIdx = findLocationIndex(startLocationId);
    if (startIdx == -1) {
        cout << "  Error: Location ID " << startLocationId << " does not exist." << endl;
        return;
    }

    int vCount = locations.size();
    DynamicArray<bool> visited;
    visited.resize(vCount, false);

    Stack<int> st;
    st.push(startIdx);

    cout << "\n  --- DFS Network Exploration from [" << startLocationId << "] "
         << locations[startIdx].name << " ---" << endl;

    int step = 1;
    while (!st.isEmpty()) {
        int u = -1;
        st.pop(u);
        if (visited[u]) {
            continue;
        }
        visited[u] = true;

        cout << "  " << setw(2) << step++ << ". [" << locations[u].locationId << "] "
             << left << setw(28) << locations[u].name
             << " (Zone: " << locations[u].zone << ")" << endl;

        // Push neighbors in list order onto temp array so stack visits in natural order
        DynamicArray<int> neighbors;
        LinkedList<Edge>::Node* cur = adjList[u].getHead();
        while (cur != nullptr) {
            if (!visited[cur->data.destIndex]) {
                neighbors.pushBack(cur->data.destIndex);
            }
            cur = cur->next;
        }
        for (int i = neighbors.size() - 1; i >= 0; i--) {
            st.push(neighbors[i]);
        }
    }
}

// =========================================================
// Team Member: Member 4 (Task ID: RW-403)
// Responsibility: Dijkstra shortest-path routing using PriorityHeap<DijkstraNode>
// Integrated In: RouteWiseSystem::findShortestRoute
// =========================================================
bool CityGraph::findShortestPath(int srcLocationId, int destLocationId, int& outDistance) const {
    outDistance = -1;
    int srcIdx = findLocationIndex(srcLocationId);
    int destIdx = findLocationIndex(destLocationId);

    if (srcIdx == -1 || destIdx == -1) {
        cout << "  Error: Invalid source or destination location ID." << endl;
        return false;
    }

    if (srcIdx == destIdx) {
        outDistance = 0;
        cout << "\n  Origin and destination are identical: [" << srcLocationId
             << "] " << locations[srcIdx].name << " (Total Distance: 0 km)" << endl;
        return true;
    }

    int vCount = locations.size();
    DynamicArray<int> dist;
    DynamicArray<int> parent;
    DynamicArray<string> parentRoad;
    DynamicArray<int> parentEdgeDist;
    DynamicArray<bool> visited;

    dist.resize(vCount, INT_MAX);
    parent.resize(vCount, -1);
    parentRoad.resize(vCount, "");
    parentEdgeDist.resize(vCount, 0);
    visited.resize(vCount, false);

    PriorityHeap<DijkstraNode> pq;
    dist[srcIdx] = 0;
    pq.push(DijkstraNode(srcIdx, 0));

    while (!pq.isEmpty()) {
        DijkstraNode current;
        pq.pop(current);
        int u = current.vertexIndex;

        if (visited[u]) {
            continue;
        }
        visited[u] = true;

        if (u == destIdx) {
            break;
        }

        LinkedList<Edge>::Node* cur = adjList[u].getHead();
        while (cur != nullptr) {
            int v = cur->data.destIndex;
            int w = cur->data.distance;
            if (!visited[v] && dist[u] != INT_MAX && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                parentRoad[v] = cur->data.roadName;
                parentEdgeDist[v] = w;
                pq.push(DijkstraNode(v, dist[v]));
            }
            cur = cur->next;
        }
    }

    if (dist[destIdx] == INT_MAX) {
        cout << "\n  No route exists between [" << srcLocationId << "] " << locations[srcIdx].name
             << " and [" << destLocationId << "] " << locations[destIdx].name << "." << endl;
        return false;
    }

    Stack<int> pathStack;
    int trace = destIdx;
    while (trace != -1) {
        pathStack.push(trace);
        trace = parent[trace];
    }

    outDistance = dist[destIdx];
    cout << "\n  --- Shortest Delivery Route (Dijkstra) ---" << endl;
    cout << "  From : [" << srcLocationId << "] " << locations[srcIdx].name << endl;
    cout << "  To   : [" << destLocationId << "] " << locations[destIdx].name << endl;
    cout << "  Total Optimal Distance: " << outDistance << " km" << endl;
    cout << "  Route Steps:" << endl;

    int prevNode = -1;
    int hopNum = 1;
    while (!pathStack.isEmpty()) {
        int currNode = -1;
        pathStack.pop(currNode);
        if (prevNode == -1) {
            cout << "    Start -> [" << locations[currNode].locationId << "] "
                 << locations[currNode].name << endl;
        } else {
            cout << "    Hop " << hopNum++ << " -> [" << locations[currNode].locationId << "] "
                 << locations[currNode].name
                 << " via " << parentRoad[currNode]
                 << " (" << parentEdgeDist[currNode] << " km)" << endl;
        }
        prevNode = currNode;
    }
    return true;
}

// =========================================================
// Team Member: Member 3 (Task ID: RW-404)
// Responsibility: Prim's Minimum Spanning Tree using PriorityHeap<MSTEdge>
// Integrated In: RouteWiseSystem::computeMST
// =========================================================
void CityGraph::computePrimMST(int startLocationId) const {
    if (locations.isEmpty()) {
        cout << "  Error: City network is empty." << endl;
        return;
    }

    int startIdx = 0;
    if (startLocationId != -1) {
        startIdx = findLocationIndex(startLocationId);
        if (startIdx == -1) {
            cout << "  Error: Start location ID " << startLocationId << " not found." << endl;
            return;
        }
    }

    int vCount = locations.size();
    DynamicArray<bool> inMST;
    inMST.resize(vCount, false);

    PriorityHeap<MSTEdge> pq;
    DynamicArray<MSTEdge> selectedEdges;
    int totalCost = 0;

    inMST[startIdx] = true;
    LinkedList<Edge>::Node* seedEdge = adjList[startIdx].getHead();
    while (seedEdge != nullptr) {
        pq.push(MSTEdge(startIdx, seedEdge->data.destIndex, seedEdge->data.distance, seedEdge->data.roadName));
        seedEdge = seedEdge->next;
    }

    while (!pq.isEmpty() && selectedEdges.size() < vCount - 1) {
        MSTEdge edge;
        pq.pop(edge);

        if (inMST[edge.toIndex]) {
            continue;
        }
        inMST[edge.toIndex] = true;
        selectedEdges.pushBack(edge);
        totalCost += edge.weight;

        LinkedList<Edge>::Node* nextEdge = adjList[edge.toIndex].getHead();
        while (nextEdge != nullptr) {
            if (!inMST[nextEdge->data.destIndex]) {
                pq.push(MSTEdge(edge.toIndex, nextEdge->data.destIndex,
                                nextEdge->data.distance, nextEdge->data.roadName));
            }
            nextEdge = nextEdge->next;
        }
    }

    cout << "\n  --- Minimum Cost Delivery Backbone (Prim's MST) ---" << endl;
    cout << "  Root Hub : [" << locations[startIdx].locationId << "] "
         << locations[startIdx].name << endl;
    cout << "  " << left << setw(24) << "From" << setw(24) << "To"
         << setw(10) << "Dist(km)" << "Road Name" << endl;
    cout << "  " << string(76, '-') << endl;

    for (int i = 0; i < selectedEdges.size(); i++) {
        const MSTEdge& e = selectedEdges[i];
        string fromLabel = "[" + to_string(locations[e.fromIndex].locationId) + "] " + locations[e.fromIndex].name;
        string toLabel = "[" + to_string(locations[e.toIndex].locationId) + "] " + locations[e.toIndex].name;
        cout << "  " << left
             << setw(24) << fromLabel.substr(0, 22)
             << setw(24) << toLabel.substr(0, 22)
             << setw(10) << e.weight
             << e.roadName << endl;
    }

    cout << "  " << string(76, '-') << endl;
    cout << "  Selected MST Edges  : " << selectedEdges.size() << " / " << (vCount - 1) << endl;
    cout << "  Total Backbone Cost : " << totalCost << " km" << endl;

    if (selectedEdges.size() < vCount - 1) {
        cout << "  Note: Graph is disconnected; MST spans only the reachable component." << endl;
    }
}

int CityGraph::getLocationCount() const {
    return locations.size();
}

int CityGraph::getRoadCount() const {
    return roadCount;
}

const DynamicArray<Location>& CityGraph::getLocations() const {
    return locations;
}

const DynamicArray<LinkedList<Edge>>& CityGraph::getAdjList() const {
    return adjList;
}

void CityGraph::clear() {
    locations.clear();
    adjList.clear();
    roadCount = 0;
}
