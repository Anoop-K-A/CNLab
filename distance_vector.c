// Distance Vector Routing (Bellman-Ford) - gcc distance_vector.c -o distance_vector
#include <stdio.h>
#define N 10
#define INF 9999

int cost[N][N], dist[N][N], n;

int main() {
    printf("Enter nodes: "); scanf("%d", &n);
    printf("Enter cost matrix (%d x %d), use 9999 for no link:\n", n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            scanf("%d", &cost[i][j]);
            dist[i][j] = cost[i][j];
        }

    // Bellman-Ford iterations
    int changed = 1;
    while (changed) {
        changed = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                for (int k = 0; k < n; k++)
                    if (dist[i][k] + cost[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + cost[k][j];
                        changed = 1;
                    }
    }

    printf("\nFinal Routing Tables:\n");
    for (int i = 0; i < n; i++) {
        printf("Node %d: ", i);
        for (int j = 0; j < n; j++)
            printf("->%d(%d) ", j, dist[i][j]);
        printf("\n");
    }
}
