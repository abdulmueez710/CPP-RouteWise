// MemTracker.cpp - definitions of the live-object counters.
#include "MemTracker.h"

int g_liveCustomers = 0;
int g_liveParcels = 0;
int g_liveLinearNodes = 0;
int g_liveHistoryNodes = 0;
int g_liveBSTNodes = 0;
int g_liveAVLNodes = 0;
int g_liveEdgeNodes = 0;

int totalLiveObjects()
{
    return g_liveCustomers + g_liveParcels + g_liveLinearNodes + g_liveHistoryNodes +
           g_liveBSTNodes + g_liveAVLNodes + g_liveEdgeNodes;
}