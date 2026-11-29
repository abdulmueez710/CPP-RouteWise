// Responsibility: Integrates HashTable, DeliveryManager, ParcelTrees, CityGraph & File I/O

#include "../include/RouteWiseSystem.h"

using namespace std;

RouteWiseSystem::RouteWiseSystem()
    : parcelTable(31), dataDirectory("data"),
    nextArrivalSequence(1), nextCustomerId(101), nextParcelId(1001) {
}


// Responsibility: Single owner cleanup of all dynamically allocated Customer* and Parcel*
// Integrated In: main.cpp (automatic RAII destruction on exit)

RouteWiseSystem::~RouteWiseSystem() {
    deliveryManager.clear();
    parcelTrees.clear();
    parcelTable.clear();
    cityGraph.clear();

    for (int i = 0; i < customers.size(); i++) {
        delete customers[i];
        customers[i] = nullptr;
    }
    customers.clear();

    for (int i = 0; i < parcels.size(); i++) {
        delete parcels[i];
        parcels[i] = nullptr;
    }
    parcels.clear();
}

string RouteWiseSystem::trimString(const string& input) const {
    int start = 0;
    int end = static_cast<int>(input.length()) - 1;
    while (start <= end && (input[start] == ' ' || input[start] == '\t' ||
        input[start] == '\r' || input[start] == '\n')) {
        start++;
    }
    while (end >= start && (input[end] == ' ' || input[end] == '\t' ||
        input[end] == '\r' || input[end] == '\n')) {
        end--;
    }
    if (start > end) {
        return "";
    }
    return input.substr(start, end - start + 1);
}

void RouteWiseSystem::splitPipeLine(const string& line, DynamicArray<string>& fields) const {
    fields.clear();
    stringstream ss(line);
    string token;
    while (getline(ss, token, '|')) {
        fields.pushBack(trimString(token));
    }
}

bool RouteWiseSystem::fileExists(const string& path) const {
    ifstream testStream(path);
    return testStream.good();
}

string RouteWiseSystem::resolveDataDirectory() const {
    const char* candidates[] = {
        "data",
        "RouteWise/data",
        "../RouteWise/data",
        "../data",
        "../../data",
        "../../RouteWise/data"
    };
    int numCandidates = 6;
    for (int i = 0; i < numCandidates; i++) {
        string probe = string(candidates[i]) + "/locations.txt";
        if (fileExists(probe)) {
            return string(candidates[i]);
        }
    }
    return "data";
}

static bool parseIntSafe(const string& text, int& outVal) {
    stringstream ss(text);
    int val = 0;
    if (!(ss >> val)) {
        return false;
    }
    char leftover = '\0';
    if (ss >> leftover) {
        return false;
    }
    outVal = val;
    return true;
}

static bool parseDoubleSafe(const string& text, double& outVal) {
    stringstream ss(text);
    double val = 0.0;
    if (!(ss >> val)) {
        return false;
    }
    char leftover = '\0';
    if (ss >> leftover) {
        return false;
    }
    outVal = val;
    return true;
}

bool RouteWiseSystem::loadLocations(const string& path) {
    ifstream fin(path);
    if (!fin.is_open()) {
        return false;
    }
    string line;
    DynamicArray<string> fields;
    while (getline(fin, line)) {
        string cleaned = trimString(line);
        if (cleaned.empty() || cleaned[0] == '#') {
            continue;
        }
        splitPipeLine(cleaned, fields);
        if (fields.size() >= 3) {
            int locId = 0;
            if (parseIntSafe(fields[0], locId)) {
                cityGraph.addLocation(locId, fields[1], fields[2]);
            }
        }
    }
    return true;
}

bool RouteWiseSystem::loadRoads(const string& path) {
    ifstream fin(path);
    if (!fin.is_open()) {
        return false;
    }
    string line;
    DynamicArray<string> fields;
    while (getline(fin, line)) {
        string cleaned = trimString(line);
        if (cleaned.empty() || cleaned[0] == '#') {
            continue;
        }
        splitPipeLine(cleaned, fields);
        if (fields.size() >= 4) {
            int srcId = 0;
            int destId = 0;
            int dist = 0;
            if (parseIntSafe(fields[0], srcId) &&
                parseIntSafe(fields[1], destId) &&
                parseIntSafe(fields[2], dist)) {
                cityGraph.addRoad(srcId, destId, dist, fields[3]);
            }
        }
    }
    return true;
}

bool RouteWiseSystem::loadCustomers(const string& path) {
    ifstream fin(path);
    if (!fin.is_open()) {
        return false;
    }
    string line;
    DynamicArray<string> fields;
    while (getline(fin, line)) {
        string cleaned = trimString(line);
        if (cleaned.empty() || cleaned[0] == '#') {
            continue;
        }
        splitPipeLine(cleaned, fields);
        if (fields.size() >= 5) {
            int custId = 0;
            int locId = 0;
            if (parseIntSafe(fields[0], custId) &&
                parseIntSafe(fields[4], locId) &&
                findCustomerById(custId) == nullptr) {
                Customer* cust = new Customer(custId, fields[1], fields[2], fields[3], locId);
                customers.pushBack(cust);
                if (custId >= nextCustomerId) {
                    nextCustomerId = custId + 1;
                }
            }
        }
    }
    return true;
}

bool RouteWiseSystem::loadParcels(const string& path) {
    ifstream fin(path);
    if (!fin.is_open()) {
        return false;
    }
    string line;
    DynamicArray<string> fields;
    while (getline(fin, line)) {
        string cleaned = trimString(line);
        if (cleaned.empty() || cleaned[0] == '#') {
            continue;
        }
        splitPipeLine(cleaned, fields);
        if (fields.size() >= 8) {
            int pId = 0;
            int senderId = 0;
            int receiverId = 0;
            int originId = 0;
            int destId = 0;
            double weight = 0.0;
            int priority = 1;
            if (!parseIntSafe(fields[0], pId) ||
                !parseIntSafe(fields[1], senderId) ||
                !parseIntSafe(fields[2], receiverId) ||
                !parseIntSafe(fields[3], originId) ||
                !parseIntSafe(fields[4], destId) ||
                !parseDoubleSafe(fields[5], weight) ||
                !parseIntSafe(fields[6], priority)) {
                continue;
            }
            string status = fields[7];

            if (parcelTable.search(pId) == nullptr) {
                Parcel* parcel = new Parcel(
                    pId, senderId, receiverId, originId, destId,
                    weight, priority, status, nextArrivalSequence++
                );
                parcels.pushBack(parcel);
                parcelTable.insert(pId, parcel);
                parcelTrees.insertParcel(parcel);

                if (status == "Delivered") {
                    deliveryManager.loadCompletedParcel(parcel);
                }
                else if (status != "Pending" && status != "Cancelled") {
                    deliveryManager.scheduleParcel(parcel, false);
                }

                if (pId >= nextParcelId) {
                    nextParcelId = pId + 1;
                }
            }
        }
    }
    return true;
}

// Team Member: Shared Integration (File I/O & Startup Pipeline)
// Responsibility: Loads city graph, customers, and parcels into all subsystems

bool RouteWiseSystem::loadAllData() {
    dataDirectory = resolveDataDirectory();
    bool locOk = loadLocations(dataDirectory + "/locations.txt");
    bool roadOk = loadRoads(dataDirectory + "/roads.txt");
    bool custOk = loadCustomers(dataDirectory + "/customers.txt");
    bool parcelOk = loadParcels(dataDirectory + "/parcels.txt");
    return locOk && roadOk && custOk && parcelOk;
}

bool RouteWiseSystem::saveLocations(const string& path) const {
    ofstream fout(path);
    if (!fout.is_open()) {
        return false;
    }
    fout << "# locationId|name|zone" << endl;
    const DynamicArray<Location>& locs = cityGraph.getLocations();
    for (int i = 0; i < locs.size(); i++) {
        fout << locs[i].locationId << "|" << locs[i].name << "|" << locs[i].zone << endl;
    }
    return true;
}

bool RouteWiseSystem::saveRoads(const string& path) const {
    ofstream fout(path);
    if (!fout.is_open()) {
        return false;
    }
    fout << "# srcLocationId|destLocationId|distanceKm|roadName" << endl;
    const DynamicArray<Location>& locs = cityGraph.getLocations();
    const DynamicArray<LinkedList<Edge>>& adj = cityGraph.getAdjList();

    for (int u = 0; u < locs.size(); u++) {
        LinkedList<Edge>::Node* cur = adj[u].getHead();
        while (cur != nullptr) {
            if (u < cur->data.destIndex) {
                fout << locs[u].locationId << "|"
                    << cur->data.destLocationId << "|"
                    << cur->data.distance << "|"
                    << cur->data.roadName << endl;
            }
            cur = cur->next;
        }
    }
    return true;
}

bool RouteWiseSystem::saveCustomers(const string& path) const {
    ofstream fout(path);
    if (!fout.is_open()) {
        return false;
    }
    fout << "# customerId|name|phone|address|locationId" << endl;
    for (int i = 0; i < customers.size(); i++) {
        fout << customers[i]->customerId << "|"
            << customers[i]->name << "|"
            << customers[i]->phone << "|"
            << customers[i]->address << "|"
            << customers[i]->locationId << endl;
    }
    return true;
}

bool RouteWiseSystem::saveParcels(const string& path) const {
    ofstream fout(path);
    if (!fout.is_open()) {
        return false;
    }
    fout << "# parcelId|senderId|receiverId|originLocationId|destinationLocationId|weightKg|priority|status" << endl;
    for (int i = 0; i < parcels.size(); i++) {
        fout << parcels[i]->parcelId << "|"
            << parcels[i]->senderId << "|"
            << parcels[i]->receiverId << "|"
            << parcels[i]->originLocationId << "|"
            << parcels[i]->destinationLocationId << "|"
            << fixed << setprecision(2) << parcels[i]->weight << "|"
            << parcels[i]->priority << "|"
            << parcels[i]->status << endl;
    }
    return true;
}

bool RouteWiseSystem::saveAllData() const {
    bool locOk = saveLocations(dataDirectory + "/locations.txt");
    bool roadOk = saveRoads(dataDirectory + "/roads.txt");
    bool custOk = saveCustomers(dataDirectory + "/customers.txt");
    bool parcelOk = saveParcels(dataDirectory + "/parcels.txt");
    return locOk && roadOk && custOk && parcelOk;
}

Customer* RouteWiseSystem::findCustomerById(int customerId) const {
    for (int i = 0; i < customers.size(); i++) {
        if (customers[i]->customerId == customerId) {
            return customers[i];
        }
    }
    return nullptr;
}

Parcel* RouteWiseSystem::findParcelById(int parcelId) const {
    return parcelTable.search(parcelId);
}

bool RouteWiseSystem::hasLocation(int locationId) const {
    return cityGraph.hasLocation(locationId);
}

bool RouteWiseSystem::customerExists(int customerId) const {
    return findCustomerById(customerId) != nullptr;
}

bool RouteWiseSystem::parcelExists(int trackingId) const {
    return findParcelById(trackingId) != nullptr;
}

bool RouteWiseSystem::locationExists(int locationId) const {
    return hasLocation(locationId);
}

void RouteWiseSystem::displayCityLocations() const {
    cityGraph.displayLocationsTable();
}

void RouteWiseSystem::displayCityNetwork() const {
    cityGraph.displayNetwork();
}

bool RouteWiseSystem::addCityLocation(int locationId, const string& name, const string& zone) {
    if (locationId <= 0 || name.empty() || zone.empty()) {
        cout << "  Error: Location ID must be positive and name/zone non-empty." << endl;
        return false;
    }
    if (!cityGraph.addLocation(locationId, name, zone)) {
        cout << "  Error: Location ID " << locationId << " already exists." << endl;
        return false;
    }
    cout << "  Added Location [" << locationId << "] " << name << " (" << zone << ")." << endl;
    return true;
}

bool RouteWiseSystem::addCityRoad(int srcId, int destId, int distance, const string& roadName) {
    if (srcId == destId) {
        cout << "  Error: Source and destination locations cannot be the same." << endl;
        return false;
    }
    if (distance <= 0) {
        cout << "  Error: Road distance must be greater than 0 km." << endl;
        return false;
    }
    if (!cityGraph.hasLocation(srcId) || !cityGraph.hasLocation(destId)) {
        cout << "  Error: One or both location IDs do not exist." << endl;
        return false;
    }
    if (!cityGraph.addRoad(srcId, destId, distance, roadName)) {
        cout << "  Error: Road between location " << srcId << " and " << destId << " already exists." << endl;
        return false;
    }
    cout << "  Added Road '" << roadName << "' (" << distance << " km) between ["
        << srcId << "] and [" << destId << "]." << endl;
    return true;
}

void RouteWiseSystem::runBFS(int startLocationId) const {
    cityGraph.bfsTraversal(startLocationId);
}

void RouteWiseSystem::runDFS(int startLocationId) const {
    cityGraph.dfsTraversal(startLocationId);
}

bool RouteWiseSystem::findShortestRoute(int srcLocationId, int destLocationId) const {
    int totalDistance = -1;
    return cityGraph.findShortestPath(srcLocationId, destLocationId, totalDistance);
}

void RouteWiseSystem::computeMST(int startLocationId) const {
    cityGraph.computePrimMST(startLocationId);
}

bool RouteWiseSystem::registerCustomer(int customerId, const string& name, const string& phone,
    const string& address, int locationId) {
    if (customerId <= 0 || name.empty() || phone.empty() || address.empty()) {
        cout << "  Error: Customer ID must be positive and all fields non-empty." << endl;
        return false;
    }
    if (findCustomerById(customerId) != nullptr) {
        cout << "  Error: Customer ID " << customerId << " already exists." << endl;
        return false;
    }
    if (!cityGraph.hasLocation(locationId)) {
        cout << "  Error: Location ID " << locationId << " does not exist in City Network." << endl;
        return false;
    }

    Customer* customer = new Customer(customerId, name, phone, address, locationId);
    customers.pushBack(customer);
    if (customerId >= nextCustomerId) {
        nextCustomerId = customerId + 1;
    }
    cout << "  Registered Customer #" << customerId << ": " << name
        << " (Location " << locationId << ")." << endl;
    return true;
}

void RouteWiseSystem::displayAllCustomers() const {
    cout << "\n  --- Registered Customers [" << customers.size() << "] ---" << endl;
    if (customers.isEmpty()) {
        cout << "  (No customers registered)" << endl;
        return;
    }
    cout << "  " << left
        << setw(8) << "ID"
        << setw(22) << "Name"
        << setw(16) << "Phone"
        << setw(8) << "LocID"
        << "Address" << endl;
    cout << "  " << string(76, '-') << endl;
    for (int i = 0; i < customers.size(); i++) {
        cout << "  ";
        customers[i]->displayRow();
    }
}

// Team Member: Shared Integration (Cross-Module Parcel Pipeline)
// Responsibility: Creates Parcel*, indexes in HashTable + BST/AVL, schedules in DeliveryManager
// Integrated In: main.cpp (Menu Option 9)

bool RouteWiseSystem::addAndScheduleParcel(int parcelId, int senderId, int receiverId,
    int originLocationId, int destinationLocationId,
    double weight, int priority) {
    if (parcelId <= 0 || weight <= 0.0 || priority < 1 || priority > 5) {
        cout << "  Error: Invalid parcel ID, weight (> 0), or priority (1..5)." << endl;
        return false;
    }
    if (parcelTable.search(parcelId) != nullptr) {
        cout << "  Error: Parcel ID " << parcelId << " already exists." << endl;
        return false;
    }
    if (findCustomerById(senderId) == nullptr || findCustomerById(receiverId) == nullptr) {
        cout << "  Error: Sender or receiver customer ID does not exist." << endl;
        return false;
    }
    if (!cityGraph.hasLocation(originLocationId) || !cityGraph.hasLocation(destinationLocationId)) {
        cout << "  Error: Origin or destination location ID does not exist." << endl;
        return false;
    }

    Parcel* parcel = new Parcel(
        parcelId, senderId, receiverId, originLocationId, destinationLocationId,
        weight, priority, "Pending", nextArrivalSequence++
    );
    parcels.pushBack(parcel);
    parcelTable.insert(parcelId, parcel);
    parcelTrees.insertParcel(parcel);
    deliveryManager.scheduleParcel(parcel, true);

    if (parcelId >= nextParcelId) {
        nextParcelId = parcelId + 1;
    }

    cout << "  Parcel #" << parcelId << " created, indexed (HashTable + BST + AVL), and placed in "
        << (parcel->isUrgent() ? "Urgent Priority Heap." : "Normal Delivery Queue.") << endl;
    return true;
}

void RouteWiseSystem::lookupParcelHash(int parcelId) const {
    int probes = 0;
    Parcel* found = parcelTable.searchWithProbes(parcelId, probes);

    cout << "\n  --- Hash Table Lookup Result (Parcel #" << parcelId << ") ---" << endl;
    cout << "  Probes Required : " << probes << endl;
    if (found == nullptr) {
        cout << "  Result          : Parcel #" << parcelId << " not found." << endl;
        return;
    }
    found->displayDetailed();

    const Location* orig = cityGraph.getLocationById(found->originLocationId);
    const Location* dest = cityGraph.getLocationById(found->destinationLocationId);
    if (orig != nullptr && dest != nullptr) {
        cout << "  Route Names     : " << orig->name << " -> " << dest->name << endl;
    }
}

void RouteWiseSystem::displaySortedParcels() const {
    parcelTrees.displaySortedParcels();
}

void RouteWiseSystem::searchAndCompareTrees(int parcelId) const {
    parcelTrees.searchAndCompare(parcelId);
}

void RouteWiseSystem::compareTrees() const {
    parcelTrees.displayComparisonReport(parcels);
}

void RouteWiseSystem::displayPendingDeliveries() const {
    deliveryManager.displayPendingUrgent();
    deliveryManager.displayPendingNormal();
}

void RouteWiseSystem::dispatchNextUrgent() {
    Parcel* dispatched = deliveryManager.dispatchNextUrgent();
    if (dispatched == nullptr) {
        cout << "  No urgent parcels are currently pending dispatch." << endl;
        return;
    }
    cout << "\n  Dispatched Urgent Parcel #" << dispatched->parcelId
        << " [" << dispatched->getPriorityLabel() << "]!" << endl;
    dispatched->displayDetailed();
    int distKm = -1;
    cityGraph.findShortestPath(dispatched->originLocationId, dispatched->destinationLocationId, distKm);
}

void RouteWiseSystem::dispatchNextNormal() {
    Parcel* dispatched = deliveryManager.dispatchNextNormal();
    if (dispatched == nullptr) {
        cout << "  No normal parcels are currently pending dispatch." << endl;
        return;
    }
    cout << "\n  Dispatched Normal Parcel #" << dispatched->parcelId << "!" << endl;
    dispatched->displayDetailed();
    int distKm = -1;
    cityGraph.findShortestPath(dispatched->originLocationId, dispatched->destinationLocationId, distKm);
}

void RouteWiseSystem::displayCompletedHistory() const {
    deliveryManager.displayCompletedHistory();
}

void RouteWiseSystem::undoLastAction() {
    string summary;
    if (deliveryManager.undoLastAction(summary)) {
        cout << "  [UNDO SUCCESS] " << summary << endl;
    }
    else {
        cout << "  [UNDO INFO] " << summary << endl;
    }
}

// Team Member: Shared Integration (Analytics & System Health)
// Responsibility: Displays live counts and metrics across all subsystems
// Integrated In: main.cpp (Menu Option 18)
void RouteWiseSystem::displaySystemSummary() const {
    cout << "\n  ========================================================" << endl;
    cout << "             RouteWise Live System Summary" << endl;
    cout << "  ========================================================" << endl;
    cout << "  City Network          : " << cityGraph.getLocationCount() << " locations, "
        << cityGraph.getRoadCount() << " roads" << endl;
    cout << "  Registered Customers  : " << customers.size() << endl;
    cout << "  Total Parcels Owned   : " << parcels.size() << endl;
    cout << "  Pending Urgent (Heap) : " << deliveryManager.getUrgentHeapCount() << endl;
    cout << "  Pending Normal (Queue): " << deliveryManager.getNormalQueueCount() << endl;
    cout << "  Completed (List)      : " << deliveryManager.getCompletedCount() << endl;
    cout << "  Undo Stack Depth      : " << deliveryManager.getUndoStackCount() << endl;
    cout << "  BST vs AVL Height     : BST=" << parcelTrees.getBSTHeight()
        << " | AVL=" << parcelTrees.getAVLHeight()
        << " (Rotations: " << parcelTrees.getTotalRotations() << ")" << endl;
    cout << "  --------------------------------------------------------" << endl;
    parcelTable.displayStats();
    cout << "  Data Directory        : " << dataDirectory << endl;
}

int RouteWiseSystem::getSuggestedCustomerId() const {
    return nextCustomerId;
}

int RouteWiseSystem::getSuggestedParcelId() const {
    return nextParcelId;
}

int RouteWiseSystem::getSuggestedLocationId() const {
    const DynamicArray<Location>& locs = cityGraph.getLocations();
    int maxId = 0;
    for (int i = 0; i < locs.size(); i++) {
        if (locs[i].locationId > maxId) {
            maxId = locs[i].locationId;
        }
    }
    return maxId + 1;
}

int RouteWiseSystem::getCustomerCount() const {
    return customers.size();
}

int RouteWiseSystem::getParcelCount() const {
    return parcels.size();
}

int RouteWiseSystem::getLocationCount() const {
    return cityGraph.getLocationCount();
}

string RouteWiseSystem::getDataDirectory() const {
    return dataDirectory;
}
