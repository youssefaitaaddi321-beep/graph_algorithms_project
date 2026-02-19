#include <stdio.h>
#include <stdlib.h>
#include "graph.h"
#include "algorithms.h"

int main() {

    int n, m;
    printf("Enter number of vehicles (nodes): ");
    scanf("%d", &n);

    printf("Enter number of links (edges): ");
    scanf("%d", &m);

    Graph* G = createGraph(n);

    for (int i = 1; i <= m; i++) {
        int u, v;
        double w;

        printf("\n--- Edge %d ---\n", i);
        printf("Enter source vehicle (u): ");
        scanf("%d", &u);
        printf("Enter destination vehicle (v): ");
        scanf("%d", &v);
        printf("Enter propagation delay between %d and %d: ", u, v);
        scanf("%lf", &w);

        addEdge(G, u, v, w);
    }

    int source, target;

    printf("\nEnter initial infected vehicle (source): ");
    scanf("%d", &source);

    printf("Enter target vehicle for fastest path computation: ");
    scanf("%d", &target);

    /***********************
     *  Infection Wave
     ***********************/
    double time[100];
    int dummyBlock[100][100] = {0}; // No edges blocked
    infectionWave(G, source, time, dummyBlock);

    printf("\n=== Infection Spread Wave ===\n");
    for (int i = 0; i < n; i++) {
        if (time[i] >= INF_TIME)
            printf("Time[%d] = NOT AFFECTED\n", i);
        else
            printf("Time[%d] = %.2f\n", i, time[i]);
    }

    /***********************
     *  Fastest Path
     ***********************/
    int parent[100];
    fastestPath(G, source, target, time, parent);

    printf("\n=== Fastest Path ===\n");

    if (time[target] >= INF_TIME) {
        printf("Fastest time to %d = NOT REACHABLE\n", target);
        printf("Path: No path — target not affected.\n");
    } else {
        printf("Fastest time to %d = %.2f\nPath: ", target, time[target]);

        int path[100], idx = 0;
        for (int v = target; v != -1; v = parent[v])
            path[idx++] = v;

        for (int i = idx - 1; i >= 0; i--)
            printf("%d ", path[i]);
        printf("\n");
    }

    /***********************
     *  Clusters
     ***********************/
    printf("\n=== Clusters ===\n");
    int visited[100] = {0};
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            printf("Cluster: ");
            dfsClusters(G, i, visited);
            printf("\n");
        }
    }

    /***********************
     *  Propagation-Critical Links
     ***********************/
    findCriticalLinks(G, source);

    return 0;
}
