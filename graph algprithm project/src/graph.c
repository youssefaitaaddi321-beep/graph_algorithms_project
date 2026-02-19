#include <stdlib.h>
#include "graph.h"

Graph* createGraph(int n) {
    Graph* G = malloc(sizeof(Graph));
    G->numVehicles = n;
    G->adjacencyList = calloc(n, sizeof(Edge*));
    return G;
}

void addEdge(Graph* G, int u, int v, double w) {
    Edge* e = malloc(sizeof(Edge));
    e->to = v;
    e->weight = w;
    e->next = G->adjacencyList[u];
    G->adjacencyList[u] = e;
}

void freeGraph(Graph* G) {
    for (int i = 0; i < G->numVehicles; i++) {
        Edge* e = G->adjacencyList[i];
        while (e != NULL) {
            Edge* tmp = e;
            e = e->next;
            free(tmp);
        }
    }
    free(G->adjacencyList);
    free(G);
}
