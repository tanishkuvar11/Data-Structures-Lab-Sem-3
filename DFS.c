#include <stdio.h>

#define MAX 10

int visited[MAX];

void dfs(int n, int a[MAX][MAX], int start) {
    visited[start] = 1;
    printf("%d ", start);

    for (int i = 0; i < n; i++) {
        if (a[start][i] && !visited[i])
            dfs(n, a, i);
    }
}

int main() {
    int n, e, a[MAX][MAX] = {0}, u, v, start;
    printf("Enter number of vertices and edges: ");
    scanf("%d %d", &n, &e);

    for (int i = 0; i < e; i++) {
        printf("Enter edge (u v): ");
        scanf("%d %d", &u, &v);
        a[u][v] = a[v][u] = 1; // Undirected graph
    }

    printf("Enter start vertex: ");
    scanf("%d", &start);

    printf("DFS Traversal: ");
    dfs(n, a, start);
    return 0;
}