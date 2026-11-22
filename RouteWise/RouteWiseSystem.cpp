#include <iostream>
#include "StorageManagement.h"
#include "DeliveryQueue.h"
#include "CityGraph.h"
using namespace std;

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
	// --------------------------------------------------------
	//  Storage setup
	// --------------------------------------------------------
	const int MAX = 100;

	StorageManagement storage;

	// Locations: plain string array (no dynamic allocation)
	string locations[MAX];
	int    locCount = 0;

	// Roads, Customers, Parcels: pointer arrays (dynamic objects)
	Road*     roads[MAX]     = {};
	Customer* customers[MAX] = {};
	Parcel*   parcels[MAX]   = {};
	int roadCount = 0, custCount = 0, parcelCount = 0;

	// ---- initialise & load ----
	storage.initializeFiles();
	storage.loadLocations(locations, locCount,   MAX);
	storage.loadRoads    (roads,     roadCount,  MAX);
	storage.loadCustomers(customers, custCount,  MAX);
	storage.loadParcels  (parcels,   parcelCount, MAX);

	cout << "\n[RouteWise] Data loaded — "
	     << locCount    << " location(s), "
	     << roadCount   << " road(s), "
	     << custCount   << " customer(s), "
	     << parcelCount << " parcel(s).\n\n";

	// --------------------------------------------------------
	//  City graph (RW-401) — built from loaded or default data
	// --------------------------------------------------------
	CityGraph cityGraph(MAX);

	if (locCount == 0)
	{
		// First run — seed default test data into arrays AND graph
		cout << "[Graph] No locations found. Loading default city network...\n";

		// --- 8 default locations ---
		const char* defaultLocs[] = {
			"Warehouse", "City Center", "University",
			"Hospital",  "Airport",     "Railway Station",
			"Industrial Area", "Residential Area"
		};
		for (int i = 0; i < 8; i++)
		{
			locations[locCount++] = defaultLocs[i];
			cityGraph.addLocation(defaultLocs[i]);
		}

		// --- default roads (undirected, distances in km) ---
		struct RoadSeed { const char* s; const char* d; int w; };
		RoadSeed seeds[] = {
			{"Warehouse",        "City Center",      5},
			{"Warehouse",        "Industrial Area",  4},
			{"Warehouse",        "Residential Area", 6},
			{"City Center",      "University",       7},
			{"City Center",      "Hospital",         3},
			{"City Center",      "Railway Station",  5},
			{"University",       "Airport",          6},
			{"University",       "Hospital",         4},
			{"Hospital",         "Residential Area", 5},
			{"Airport",          "Railway Station",  8},
			{"Industrial Area",  "Railway Station",  7},
			{"Residential Area", "City Center",      6}
		};
		int numSeeds = 12;
		for (int i = 0; i < numSeeds && roadCount < MAX; i++)
		{
			Road* r       = new Road();
			r->source      = seeds[i].s;
			r->destination = seeds[i].d;
			r->distance    = seeds[i].w;
			roads[roadCount++] = r;
			cityGraph.addRoad(seeds[i].s, seeds[i].d, seeds[i].w);
		}
		cout << "[Graph] Default network ready: "
		     << locCount << " locations, " << roadCount << " roads.\n";
	}
	else
	{
		// Subsequent runs — populate graph from loaded arrays
		for (int i = 0; i < locCount;  i++)
			cityGraph.addLocation(locations[i]);
		for (int i = 0; i < roadCount; i++)
			cityGraph.addRoad(roads[i]->source, roads[i]->destination,
			                  roads[i]->distance);
		cout << "[Graph] City network restored: "
		     << cityGraph.getNumVertices() << " vertices.\n";
	}

	// --------------------------------------------------------
	//  Delivery queues
	// --------------------------------------------------------
	DeliveryQueue normalQueue;   // FIFO — RW-201

	// --------------------------------------------------------
	//  Main menu loop
	// --------------------------------------------------------
	int choice;
	
	do {
		menu();
		cout << "Enter the choice: ";
		cin >> choice;

		switch (choice)
		{
		case 1:
			// 1.  Register Customer 

			break;
		case 2:
			// 2.  Register Parcel 

			break;
		case 3:
			// 3.  Search Parcel 

			break;
		case 4:
		{
			// 4.  Add Normal Delivery Request (RW-201 — FIFO Queue)
			int tid;
			cout << "\nEnter Tracking ID (number) to queue for normal delivery: ";
			cin >> tid;

			bool found = false;
			for (int i = 0; i < parcelCount; i++)
			{
				if (parcels[i]->trackingId == tid)
				{
					normalQueue.enqueue(parcels[i]);
					parcels[i]->status = ST_QUEUED_NORMAL;
					cout << "[Queue] Parcel " << tid
					     << " added to Normal Delivery Queue. "
					     << "Position: " << normalQueue.getSize() << "\n";
					found = true;
					break;
				}
			}
			if (!found)
				cout << "[Queue] Error: Parcel with Tracking ID "
				     << tid << " not found.\n";
			break;
		}
		case 5:
			// 5.  Add Urgent Delivery Request 

			break;
		case 6:
			// 6.  Process Next Delivery 

			break;
		case 7:
			// 7.  Mark Parcel as Delivered 

			break;
		case 8:
			// 8.  Undo Last Operation 

			break;
		case 9:
			// 9.  Display Pending Deliveries (RW-201)
			normalQueue.display();
			break;
		case 10:
			// 10. Display Parcel Records 

			break;
		case 11:
			// 11. Display City Network (RW-401)
			cityGraph.displayNetwork();
			break;
		case 12:
			// 12. BFS Network Traversal 

			break;
		case 13:
			// 13. DFS Network Traversal 

			break;
		case 14:
			// 14. Find Shortest Delivery Route 

			break;
		case 15:
			// 15. Generate Minimum Delivery Network 

			break;
		case 16:
			// 16. Compare BST and AVL Performance 

			break;
		case 17:
			// 17. Display System Statistics 

			break;
		case 18:
			// 18. Exit — save all data before quitting
			cout << "\n[RouteWise] Saving data...\n";
			storage.saveLocations(locations, locCount);
			storage.saveRoads    (roads,     roadCount);
			storage.saveCustomers(customers, custCount);
			storage.saveParcels  (parcels,   parcelCount);
			cout << "[RouteWise] All data saved. Goodbye!\n";
			break;
		default:
			cout << "\nInvalid Input!\n";
			break;
		}

		if (choice == 18) break;

	} while (1);

	// --------------------------------------------------------
	//  Free all dynamically allocated memory
	// --------------------------------------------------------
	for (int i = 0; i < roadCount;   i++) delete roads[i];
	for (int i = 0; i < custCount;   i++) delete customers[i];
	for (int i = 0; i < parcelCount; i++) delete parcels[i];

	return 0;
}