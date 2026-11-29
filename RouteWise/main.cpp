// Team Member: Shared Integration (All Members)
// Responsibility: Console driver with 18-option menu and safe input handling
// Integrated In: RouteWiseSystem


#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include "include/RouteWiseSystem.h"

using namespace std;

static string sanitizePipeInput(const string& input) {
    string cleaned = input;
    for (int i = 0; i < static_cast<int>(cleaned.length()); i++) {
        if (cleaned[i] == '|') {
            cleaned[i] = '-';
        }
    }
    return cleaned;
}

static bool readIntInput(const string& prompt, int& outVal) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return false;
        }
        stringstream ss(line);
        int value = 0;
        char extra = '\0';
        if ((ss >> value) && !(ss >> extra)) {
            outVal = value;
            return true;
        }
        cout << "  Invalid integer input. Please try again." << endl;
    }
}

static bool readDoubleInput(const string& prompt, double& outVal) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return false;
        }
        stringstream ss(line);
        double value = 0.0;
        char extra = '\0';
        if ((ss >> value) && !(ss >> extra)) {
            outVal = value;
            return true;
        }
        cout << "  Invalid decimal number. Please try again." << endl;
    }
}

static bool readStringInput(const string& prompt, string& outVal) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return false;
        }
        int start = 0;
        int end = static_cast<int>(line.length()) - 1;
        while (start <= end && (line[start] == ' ' || line[start] == '\t' || line[start] == '\r')) {
            start++;
        }
        while (end >= start && (line[end] == ' ' || line[end] == '\t' || line[end] == '\r')) {
            end--;
        }
        if (start <= end) {
            outVal = sanitizePipeInput(line.substr(start, end - start + 1));
            return true;
        }
        cout << "  Input cannot be empty. Please try again." << endl;
    }
}

static bool readNewId(const RouteWiseSystem& system, const string& label, bool isParcel, int& outId) {
    while (true) {
        if (!readIntInput("  Enter " + label + " ID: ", outId)) {
            return false;
        }
        if (outId <= 0) {
            cout << "  Error: " << label << " ID must be positive." << endl;
            continue;
        }
        bool exists = isParcel ? system.parcelExists(outId) : system.customerExists(outId);
        if (exists) {
            cout << "  Error: " << label << " ID already exists." << endl;
            continue;
        }
        return true;
    }
}

static bool readExistingCustomerId(const RouteWiseSystem& system, const string& prompt, int& custId) {
    while (true) {
        if (!readIntInput(prompt, custId)) {
            return false;
        }
        if (!system.customerExists(custId)) {
            cout << "  Error: Customer ID " << custId << " does not exist." << endl;
            continue;
        }
        return true;
    }
}

static bool readExistingLocationId(const RouteWiseSystem& system, const string& prompt, int& locId) {
    while (true) {
        if (!readIntInput(prompt, locId)) {
            return false;
        }
        if (!system.locationExists(locId)) {
            cout << "  Error: Location ID " << locId << " does not exist in City Network." << endl;
            continue;
        }
        return true;
    }
}

static bool readValidWeight(double& weight) {
    while (true) {
        if (!readDoubleInput("  Enter Weight (kg): ", weight)) {
            return false;
        }
        if (weight <= 0.0) {
            cout << "  Error: Weight must be greater than 0." << endl;
            continue;
        }
        return true;
    }
}

static bool readValidPriority(int& prio) {
    while (true) {
        if (!readIntInput("  Enter Priority (1=Normal, 2=Express, 3=Urgent, 4=Emergency, 5=Critical): ", prio)) {
            return false;
        }
        if (prio < 1 || prio > 5) {
            cout << "  Error: Priority must be between 1 and 5." << endl;
            continue;
        }
        return true;
    }
}

static void handleRegisterCustomer(RouteWiseSystem& system) {
    if (system.getLocationCount() == 0) {
        cout << "  Error: No locations registered in City Network." << endl;
        return;
    }
    system.displayCityLocations();
    int custId = 0, locId = 0;
    string name, phone, address;
    cout << "  (Suggested Next Customer ID: " << system.getSuggestedCustomerId() << ")" << endl;
    if (!readNewId(system, "Customer", false, custId)) return;
    if (!readStringInput("  Enter Full Name: ", name)) return;
    if (!readStringInput("  Enter Phone Number: ", phone)) return;
    if (!readStringInput("  Enter Street Address: ", address)) return;
    if (!readExistingLocationId(system, "  Enter Location ID: ", locId)) return;
    system.registerCustomer(custId, name, phone, address, locId);
}

static void handleRegisterParcel(RouteWiseSystem& system) {
    if (system.getCustomerCount() == 0 || system.getLocationCount() == 0) {
        cout << "  Error: Customers and city locations must exist before registering a parcel." << endl;
        return;
    }
    system.displayAllCustomers();
    system.displayCityLocations();
    int pId = 0, sId = 0, rId = 0, oId = 0, dId = 0, prio = 1;
    double weight = 0.0;
    cout << "  (Suggested Next Parcel ID: " << system.getSuggestedParcelId() << ")" << endl;
    if (!readNewId(system, "Parcel", true, pId)) return;
    if (!readExistingCustomerId(system, "  Enter Sender Customer ID: ", sId)) return;
    if (!readExistingCustomerId(system, "  Enter Receiver Customer ID: ", rId)) return;
    if (!readExistingLocationId(system, "  Enter Origin Location ID: ", oId)) return;
    if (!readExistingLocationId(system, "  Enter Destination Location ID: ", dId)) return;
    if (!readValidWeight(weight)) return;
    if (!readValidPriority(prio)) return;
    system.addAndScheduleParcel(pId, sId, rId, oId, dId, weight, prio);
}

void menu()
{
    cout << "========================================\n";
    cout << "\tROUTEWISE DELIVERY SYSTEM\n";
    cout << "========================================\n";
    cout << "1.  Register Customer\n";
    cout << "2.  Register Parcel\n";
    cout << "3.  Search Parcel\n";
    cout << "4.  Add Normal Delivery Request\n";
    cout << "5.  Add Urgent Delivery Request\n";
    cout << "6.  Process Next Delivery\n";
    cout << "7.  Mark Parcel as delivered\n";
    cout << "8.  Undo Last Operation\n";
    cout << "9.  Display Pending Deliveries\n";
    cout << "10. Display Parcel Records\n";
    cout << "11. Display City Network\n";
    cout << "12. BFS Network Traversal\n";
    cout << "13. DFS Network Traversal\n";
    cout << "14. Find Shortest Delivery Route\n";
    cout << "15. Generate Minimum Delivery Network\n";
    cout << "16. Compare BST and AVL Performance\n";
    cout << "17. Display System Statistics\n";
    cout << "18. Exit\n";

}

// Team Member: Shared Integration (All Members)
// Responsibility: Entry point bootstrapping RouteWiseSystem and running menu loop
// Integrated In: RouteWiseSystem

int main() {
    RouteWiseSystem system;

    cout << "Loading RouteWise data files..." << endl;
    if (system.loadAllData()) {
        cout << "Loaded data from '" << system.getDataDirectory() << "/' ("
            << system.getCustomerCount() << " customers, "
            << system.getParcelCount() << " parcels)." << endl;
    }
    else {
        cout << "Warning: Some data files could not be loaded from '"
            << system.getDataDirectory() << "/'. Starting with partial/empty state." << endl;
    }

    int choice = -1;
    while (true) {
        menu();
        if (!readIntInput("Select an option (1-18): ", choice)) {
            break;
        }

        if (choice == 18) {
            cout << "\nExiting RouteWise. Goodbye!" << endl;
            break;
        }

        // Team Member: Shared Integration (Menu Dispatch Block)
        // Responsibility: Routes each of the 18 options to its subsystem
        // Integrated In: RouteWiseSystem
        switch (choice) {
        case 1: {
            handleRegisterCustomer(system);
            break;
        }
        case 2: {
            handleRegisterParcel(system);
            break;
        }
        case 3: {
            // Search Parcel (Hash Table)
            int pId = 0;
            if (!readIntInput("  Enter Parcel ID to lookup in Hash Table: ", pId)) break;
            system.lookupParcelHash(pId);
            break;
        }
        case 4: {
            // Add Normal Delivery Request (dispatch next normal)
            system.dispatchNextNormal();
            break;
        }
        case 5: {
            // Add Urgent Delivery Request (dispatch next urgent)
            system.dispatchNextUrgent();
            break;
        }
        case 6: {
            // Process Next Delivery (dispatch next normal)
            system.dispatchNextNormal();
            break;
        }
        case 7: {
            // Mark Parcel as Delivered (dispatch next urgent)
            system.dispatchNextUrgent();
            break;
        }
        case 8: {
            // Undo Last Operation
            system.undoLastAction();
            break;
        }
        case 9: {
            // Display Pending Deliveries
            system.displayPendingDeliveries();
            break;
        }
        case 10: {
            // Display Parcel Records (sorted by ID via AVL)
            system.displaySortedParcels();
            break;
        }
        case 11: {
            // Display City Network
            system.displayCityLocations();
            system.displayCityNetwork();
            break;
        }
        case 12: {
            // BFS Network Traversal
            system.displayCityLocations();
            int startId = 0;
            if (!readIntInput("  Enter Start Location ID for BFS: ", startId)) break;
            system.runBFS(startId);
            break;
        }
        case 13: {
            // DFS Network Traversal
            system.displayCityLocations();
            int startId = 0;
            if (!readIntInput("  Enter Start Location ID for DFS: ", startId)) break;
            system.runDFS(startId);
            break;
        }
        case 14: {
            // Find Shortest Delivery Route (Dijkstra)
            system.displayCityLocations();
            int srcId = 0, destId = 0;
            if (!readIntInput("  Enter Origin Location ID: ", srcId)) break;
            if (!readIntInput("  Enter Destination Location ID: ", destId)) break;
            system.findShortestRoute(srcId, destId);
            break;
        }
        case 15: {
            // Generate Minimum Delivery Network (Prim's MST)
            system.displayCityLocations();
            int startId = 0;
            if (!readIntInput("  Enter Root Hub Location ID (or 0 for default Hub): ", startId)) break;
            system.computeMST(startId == 0 ? -1 : startId);
            break;
        }
        case 16: {
            // Compare BST and AVL Performance
            system.compareTrees();
            int pId = 0;
            if (!readIntInput("\n  Enter Parcel ID to compare single-key search (or 0 to skip): ", pId)) break;
            if (pId > 0) {
                system.searchAndCompareTrees(pId);
            }
            break;
        }
        case 17: {
            // Display System Statistics
            system.displaySystemSummary();
            if (system.saveAllData()) {
                cout << "\n  [SAVED] All locations, roads, customers, and parcels saved to '"
                    << system.getDataDirectory() << "/'." << endl;
            }
            else {
                cout << "\n  [ERROR] Failed to write one or more data files." << endl;
            }
            break;
        }
        default: {
            cout << "  Invalid option. Please choose between 1 and 18." << endl;
            break;
        }
        }
    }

    return 0;
}
