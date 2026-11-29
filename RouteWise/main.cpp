#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include "include/RouteWiseSystem.h"

using namespace std;

static string sanitizePipeInput(const string &input)
{
    string cleaned = input;
    for (int i = 0; i < static_cast<int>(cleaned.length()); i++)
    {
        if (cleaned[i] == '|')
        {
            cleaned[i] = '-';
        }
    }
    return cleaned;
}

static bool readIntInput(const string &prompt, int &outVal)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
        {
            return false;
        }
        stringstream ss(line);
        int value = 0;
        char extra = '\0';
        if ((ss >> value) && !(ss >> extra))
        {
            outVal = value;
            return true;
        }
        cout << "  Invalid integer input. Please try again." << endl;
    }
}

static bool readDoubleInput(const string &prompt, double &outVal)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
        {
            return false;
        }
        stringstream ss(line);
        double value = 0.0;
        char extra = '\0';
        if ((ss >> value) && !(ss >> extra))
        {
            outVal = value;
            return true;
        }
        cout << "  Invalid decimal number. Please try again." << endl;
    }
}

static bool readStringInput(const string &prompt, string &outVal)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
        {
            return false;
        }
        int start = 0;
        int end = static_cast<int>(line.length()) - 1;
        while (start <= end && (line[start] == ' ' || line[start] == '\t' || line[start] == '\r'))
        {
            start++;
        }
        while (end >= start && (line[end] == ' ' || line[end] == '\t' || line[end] == '\r'))
        {
            end--;
        }
        if (start <= end)
        {
            outVal = sanitizePipeInput(line.substr(start, end - start + 1));
            return true;
        }
        cout << "  Input cannot be empty. Please try again." << endl;
    }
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

int main()
{
    RouteWiseSystem system;

    cout << "Loading RouteWise data files..." << endl;
    if (system.loadAllData())
    {
        cout << "Loaded data from '" << system.getDataDirectory() << "/' ("
             << system.getCustomerCount() << " customers, "
             << system.getParcelCount() << " parcels)." << endl;
    }
    else
    {
        cout << "Warning: Some data files could not be loaded from '"
             << system.getDataDirectory() << "/'. Starting with partial/empty state." << endl;
    }

    int choice = -1;
    while (true)
    {
        menu();
        if (!readIntInput("Select an option (1-18): ", choice))
        {
            break;
        }

        if (choice == 18)
        {
            if (system.saveAllData())
            {
                cout << "\n  [SAVED] All data written to '" << system.getDataDirectory() << "/'." << endl;
            }
            else
            {
                cout << "\n  [WARNING] Could not save one or more data files." << endl;
            }
            cout << "\nExiting RouteWise. Goodbye!" << endl;
            break;
        }

        switch (choice)
        {
        case 1:
        {
            // Register Customer
            system.displayCityLocations();
            int custId = 0, locId = 0;
            string name, phone, address;
            cout << "  (Suggested Next Customer ID: " << system.getSuggestedCustomerId() << ")" << endl;

            if (!readIntInput("  Enter Customer ID: ", custId))
                break;
            if (system.customerExists(custId))
            {
                cout << "  Error: Customer ID " << custId << " already exists. Returning to menu." << endl;
                break;
            }

            if (!readStringInput("  Enter Full Name: ", name))
                break;
            if (!readStringInput("  Enter Phone Number: ", phone))
                break;
            if (!readStringInput("  Enter Street Address: ", address))
                break;

            while (true)
            {
                if (!readIntInput("  Enter Location ID: ", locId))
                    break;
                if (system.locationExists(locId))
                    break;
                cout << "  Error: Location ID " << locId << " does not exist. Please enter a valid Location ID." << endl;
            }
            if (!system.locationExists(locId))
                break;

            system.registerCustomer(custId, name, phone, address, locId);
            break;
        }
        case 2:
        {
            // Register Parcel
            system.displayAllCustomers();
            system.displayCityLocations();
            int pId = 0, sId = 0, rId = 0, oId = 0, dId = 0, prio = 1;
            double weight = 0.0;
            cout << "  (Suggested Next Parcel ID: " << system.getSuggestedParcelId() << ")" << endl;

            while (true)
            {
                if (!readIntInput("  Enter Parcel ID: ", pId))
                    break;
                if (!system.parcelExists(pId))
                    break;
                cout << "  Error: Parcel ID " << pId << " already exists. Please enter a unique Parcel ID." << endl;
            }
            if (system.parcelExists(pId))
                break;

            while (true)
            {
                if (!readIntInput("  Enter Sender Customer ID: ", sId))
                    break;
                if (system.customerExists(sId))
                    break;
                cout << "  Error: Customer ID " << sId << " not found. Please enter a registered Customer ID." << endl;
            }
            if (!system.customerExists(sId))
                break;

            while (true)
            {
                if (!readIntInput("  Enter Receiver Customer ID: ", rId))
                    break;
                if (system.customerExists(rId))
                    break;
                cout << "  Error: Customer ID " << rId << " not found. Please enter a registered Customer ID." << endl;
            }
            if (!system.customerExists(rId))
                break;

            while (true)
            {
                if (!readIntInput("  Enter Origin Location ID: ", oId))
                    break;
                if (system.locationExists(oId))
                    break;
                cout << "  Error: Location ID " << oId << " does not exist. Please enter a valid Location ID." << endl;
            }
            if (!system.locationExists(oId))
                break;

            while (true)
            {
                if (!readIntInput("  Enter Destination Location ID: ", dId))
                    break;
                if (system.locationExists(dId))
                    break;
                cout << "  Error: Location ID " << dId << " does not exist. Please enter a valid Location ID." << endl;
            }
            if (!system.locationExists(dId))
                break;

            if (!readDoubleInput("  Enter Weight (kg): ", weight))
                break;
            if (!readIntInput("  Enter Priority (1=Normal, 2=Express, 3=Urgent, 4=Emergency, 5=Critical): ", prio))
                break;
            system.addAndScheduleParcel(pId, sId, rId, oId, dId, weight, prio);
            break;
        }
        case 3:
        {
            // Search Parcel (Hash Table)
            int pId = 0;
            if (!readIntInput("  Enter Parcel ID to lookup in Hash Table: ", pId))
                break;
            system.lookupParcelHash(pId);
            break;
        }
        case 4:
        {
            // Add Normal Delivery Request (dispatch next normal)
            system.dispatchNextNormal();
            break;
        }
        case 5:
        {
            // Add Urgent Delivery Request (dispatch next urgent)
            system.dispatchNextUrgent();
            break;
        }
        case 6:
        {
            // Process Next Delivery (dispatch next normal)
            system.dispatchNextNormal();
            break;
        }
        case 7:
        {
            // Mark Parcel as Delivered (dispatch next urgent)
            system.dispatchNextUrgent();
            break;
        }
        case 8:
        {
            // Undo Last Operation
            system.undoLastAction();
            break;
        }
        case 9:
        {
            // Display Pending Deliveries
            system.displayPendingDeliveries();
            break;
        }
        case 10:
        {
            // Display Parcel Records (sorted by ID via AVL)
            system.displaySortedParcels();
            break;
        }
        case 11:
        {
            // Display City Network
            system.displayCityLocations();
            system.displayCityNetwork();
            break;
        }
        case 12:
        {
            // BFS Network Traversal
            system.displayCityLocations();
            int startId = 0;
            if (!readIntInput("  Enter Start Location ID for BFS: ", startId))
                break;
            system.runBFS(startId);
            break;
        }
        case 13:
        {
            // DFS Network Traversal
            system.displayCityLocations();
            int startId = 0;
            if (!readIntInput("  Enter Start Location ID for DFS: ", startId))
                break;
            system.runDFS(startId);
            break;
        }
        case 14:
        {
            // Find Shortest Delivery Route (Dijkstra)
            system.displayCityLocations();
            int srcId = 0, destId = 0;
            if (!readIntInput("  Enter Origin Location ID: ", srcId))
                break;
            if (!readIntInput("  Enter Destination Location ID: ", destId))
                break;
            system.findShortestRoute(srcId, destId);
            break;
        }
        case 15:
        {
            // Generate Minimum Delivery Network (Prim's MST)
            system.displayCityLocations();
            int startId = 0;
            if (!readIntInput("  Enter Root Hub Location ID (or 0 for default Hub): ", startId))
                break;
            system.computeMST(startId == 0 ? -1 : startId);
            break;
        }
        case 16:
        {
            // Compare BST and AVL Performance
            system.compareTrees();
            int pId = 0;
            if (!readIntInput("\n  Enter Parcel ID to compare single-key search (or 0 to skip): ", pId))
                break;
            if (pId > 0)
            {
                system.searchAndCompareTrees(pId);
            }
            break;
        }
        case 17:
        {
            // Display System Statistics
            system.displaySystemSummary();
            if (system.saveAllData())
            {
                cout << "\n  [SAVED] All locations, roads, customers, and parcels saved to '"
                     << system.getDataDirectory() << "/'." << endl;
            }
            else
            {
                cout << "\n  [ERROR] Failed to write one or more data files." << endl;
            }
            break;
        }
        default:
        {
            cout << "  Invalid option. Please choose between 1 to 18." << endl;
            break;
        }
        }
    }

    return 0;
}
