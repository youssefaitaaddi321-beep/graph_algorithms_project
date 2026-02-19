#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "graph.h"

void infectionWave(Graph* G, int source, double* time, int blocked[][100]);
void fastestPath(Graph* G, int source, int target, double* time, int parent[]);
void dfsClusters(Graph* G, int u, int visited[]);
void findCriticalLinks(Graph* G, int source);

#endif

