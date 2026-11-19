#include<iostream>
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
			// 4.  Add Normal Delivery Request 

			break;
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
			// 9.  Display Pending Deliveries 

			break;
		case 10:
			// 10. Display Parcel Records 

			break;
		case 11:
			// 11. Display City Network 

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

			break;
		default:
			cout << "\nInvalid Input!\n";
			break;
		}

		if (choice == 18) break;


	} while (1);
	


	return 0;
}