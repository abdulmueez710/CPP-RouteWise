# CPP-RouteWise
# RouteWise — Smart Delivery & Route Optimization System

**Course:** CL2001 – Data Structures Lab (Semester Project)  
**Platform:** Console-based C++ Application (Custom Data Structures — No STL Containers)  
**Team Members:** Ahmad Afan Khan,Abdul Mueez, Kamran Abbas , Faisal Ali.

---

## 1. Project Overview
**RouteWise** is a console-based delivery management and route-optimization system for a courier company operating across a multi-location city network. It integrates custom-built linear, tree, heap, hash, and graph data structures into one unified 18-option interactive menu to handle customer/parcel registration, normal and urgent dispatch, delivery history, single-step undo, fast tracking lookups, network traversal, shortest-path routing, and minimum-cost network planning.

---

## 2. Key Features
- **Customer & Parcel Management:** Dynamic memory allocation and custom array storage for customer and parcel records.
- **Fast Tracking Lookup:** Custom Hash Table with Open Addressing (Probing) for $O(1)$ average-time parcel lookup by Tracking ID.
- **Normal & Urgent Dispatch:** Custom FIFO Queue for routine parcels and custom Priority Heap for urgent parcels (with arrival-order tie-breaking).
- **Delivery History & Undo:** Custom Linked List for completed deliveries and custom Stack to undo the most recent status change.
- **Ordered Indexing & Tree Balancing:** Custom BST and self-balancing AVL Tree with side-by-side tree height comparison.
- **City Road Network & Routing:** Dual Graph representation (Adjacency List & Adjacency Matrix) supporting BFS, DFS, Dijkstra's Shortest Path, and Minimum Spanning Tree (MST).

---

## 3. Data Structures & Time Complexity Summary

| Module / Operation | Custom Data Structure | Average Time Complexity | Worst-Case Time Complexity |
| :--- | :--- | :--- | :--- |
| Fast Parcel Lookup | Hash Table (Probing) | $O(1)$ | $O(n)$ |
| Normal Delivery Enqueue / Dequeue | Linked Queue | $O(1)$ | $O(1)$ |
| Urgent Delivery Insert / Extract | Binary Priority Heap | $O(\log n)$ | $O(\log n)$ |
| Completed Delivery Log | Linked List | $O(1)$ insert / $O(n)$ search | $O(n)$ |
| Undo Last Operation | Stack | $O(1)$ | $O(1)$ |
| Ordered Parcel Index (Unbalanced) | Binary Search Tree (BST) | $O(\log n)$ | $O(n)$ |
| Balanced Parcel Index | AVL Tree | $O(\log n)$ | $O(\log n)$ |
| Network Traversal (BFS / DFS) | Graph (Adj List) + Queue/Stack | $O(V + E)$ | $O(V + E)$ |
| Shortest Delivery Route | Graph + Priority Heap (Dijkstra) | $O((V + E) \log V)$ | $O((V + E) \log V)$ |
| Minimum-Cost Delivery Network | Graph (Prim's / Kruskal's MST) | $O(E \log V)$ | $O(E \log V)$ |

---

## 4. How to Build & Run

### Option A: Visual Studio
1. Clone this repository: `git clone https://github.com/abdulmueez710/RouteWise.git`
2. Open **`RouteWise.sln`** in Visual Studio.
3. Ensure the `data/` folder (`customers.txt`, `parcels.txt`, `network.txt`) is in the project working directory.
4. Press **`Ctrl + F5`** (or click **Local Windows Debugger**) to build and run.

### Option B: g++ (Command Line / VS Code)
```bash
g++ main.cpp -o routewise
./routewise
