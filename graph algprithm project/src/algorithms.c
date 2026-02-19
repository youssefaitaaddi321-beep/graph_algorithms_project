#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include "graph.h"
#include "algorithms.h"

#define INF_TIME 1e18


/*************************************************
 *  INFECTION WAVE  (uses Dijkstra-like logic)
 *************************************************/
void infectionWave(Graph* G, int source, double* time, int blocked[][100]) {

    int n = G->numVehicles;

    // Init times
    for (int i = 0; i < n; i++)
        time[i] = INF_TIME;

    time[source] = 0.0;

    int visited[100] = {0};

    for (;;) {
        double best = INF_TIME;
        int u = -1;

        // Pick non-visited node with smallest time
        for (int i = 0; i < n; i++) {
            if (!visited[i] && time[i] < best) {
                best = time[i];
                u = i;
            }
        }

        if (u == -1) break;
        visited[u] = 1;

        // Relax edges
        Edge* e = G->adjacencyList[u];
        while (e != NULL) {

            int v = e->to;

            // NEW: ignore this edge if temporarily blocked
            if (!blocked[u][v]) {
                double newTime = time[u] + e->weight;
                if (newTime < time[v]) {
                    time[v] = newTime;
                }
            }

            e = e->next;
        }
    }
}


/*************************************************
 *  FASTEST PATH (same as before)
 *************************************************/
void fastestPath(Graph* G, int source, int target, double* time, int parent[]) {

    int n = G->numVehicles;

    for (int i = 0; i < n; i++) {
        time[i] = INF_TIME;
        parent[i] = -1;
    }

    time[source] = 0.0;
    int visited[100] = {0};

    for (;;) {
        double best = INF_TIME;
        int u = -1;

        for (int i = 0; i < n; i++) {
            if (!visited[i] && time[i] < best) {
                best = time[i];
                u = i;
            }
        }

        if (u == -1) break;
        visited[u] = 1;

        Edge* e = G->adjacencyList[u];
        while (e != NULL) {
            int v = e->to;
            double newTime = time[u] + e->weight;

            if (newTime < time[v]) {
                time[v] = newTime;
                parent[v] = u;
            }

            e = e->next;
        }
    }
}


/*************************************************
 *  CLUSTER DETECTION (DFS)
 *************************************************/
void dfsClusters(Graph* G, int u, int visited[]) {
    visited[u] = 1;
    printf("%d ", u);

    Edge* e = G->adjacencyList[u];
    while (e != NULL) {
        int v = e->to;
        if (!visited[v])
            dfsClusters(G, v, visited);
        e = e->next;
    }
}


/*************************************************
 *  PROPAGATION-CRITICAL LINKS DETECTOR
 *************************************************/
void findCriticalLinks(Graph* G, int source) {

    int n = G->numVehicles;
    int blocked[100][100] = {0};   // All edges initially allowed

    double timeOriginal[100];
    infectionWave(G, source, timeOriginal, blocked);

    int originalInfected = 0;
    for (int i = 0; i < n; i++)
        if (timeOriginal[i] < INF_TIME)
            originalInfected++;

    printf("\n=== Propagation-Critical Links ===\n");

    double timeTemp[100];

    // Test each edge
    for (int u = 0; u < n; u++) {
        Edge* e = G->adjacencyList[u];
        while (e != NULL) {

            int v = e->to;

            // Block u -> v temporarily
            blocked[u][v] = 1;

            infectionWave(G, source, timeTemp, blocked);

            int newInfected = 0;
            for (int i = 0; i < n; i++)
                if (timeTemp[i] < INF_TIME)
                    newInfected++;

            if (newInfected < originalInfected) {
                printf("Critical link: %d -> %d   \n",
                    u, v, originalInfected, newInfected);
            }

            // Restore the link
            blocked[u][v] = 0;

            e = e->next;
        }
    }
}
