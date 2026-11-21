#ifndef MEMTRACKER_H
#define MEMTRACKER_H
// MemTracker.h - declarations of the live-object counters.
// Every dynamically allocated record or node type increments its counter in its
// constructor and decrements it in its destructor. This is the application's OWN
// bookkeeping (used by the statistics/audit screen); it is not a replacement for an
// external leak detector such as valgrind.

extern int g_liveCustomers;
extern int g_liveParcels;
extern int g_liveLinearNodes;  // Queue and Stack nodes
extern int g_liveHistoryNodes; // completed-delivery linked list nodes
extern int g_liveBSTNodes;
extern int g_liveAVLNodes;
extern int g_liveEdgeNodes; // adjacency-list nodes

int totalLiveObjects();

#endif