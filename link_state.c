// Link State Routing (Dijkstra) - gcc link_state.c -o link_state
#include <stdio.h>
#define N 10
#define INF 9999

int cost[N][N], dist[N], visited[N], n;

int main() {
    printf("Enter nodes: "); scanf("%d", &n);
    printf("Enter cost matrix (%d x %d), use 9999 for no link:\n", n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &cost[i][j]);

    int src;
    printf("Source node (0 to %d): ", n-1); scanf("%d", &src);

    for (int i = 0; i < n; i++) { dist[i] = cost[src][i]; visited[i] = 0; }
    dist[src] = 0; visited[src] = 1;

    for (int count = 0; count < n-1; count++) {
        int min = INF, u = -1;
        for (int v = 0; v < n; v++)
            if (!visited[v] && dist[v] < min) { min = dist[v]; u = v; }
        if (u == -1) break;
        visited[u] = 1;
        for (int v = 0; v < n; v++)
            if (!visited[v] && cost[u][v] != INF && dist[u]+cost[u][v] < dist[v])
                dist[v] = dist[u] + cost[u][v];
    }

    printf("\nShortest distances from node %d:\n", src);
    for (int i = 0; i < n; i++)
        printf("  Node %d -> Node %d : %d\n", src, i, dist[i]);
}
