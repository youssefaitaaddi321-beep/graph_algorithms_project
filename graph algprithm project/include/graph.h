#ifndef GRAPH_H
#define GRAPH_H

#define INF 1e18
#define INF_TIME 1e18   

typedef struct Edge {
    int to;
    double weight;
    struct Edge* next;
} Edge;

typedef struct {
    int numVehicles;
    Edge** adjacencyList;
} Graph;

Graph* createGraph(int n);
void addEdge(Graph* G, int u, int v, double w);
void freeGraph(Graph* G);

#endif

