#include <stdio.h>

#define MAX 10

void bfs(int n, int a[MAX][MAX], int start) {
    int visited[MAX] = {0}, queue[MAX], front = 0, rear = 0;
    visited[start] = 1;
    queue[rear++] = start;

    printf("BFS Traversal: ");
    while (front < rear) {
        int node = queue[front++];
        printf("%d ", node);
        for (int i = 0; i < n; i++) {
            if (a[node][i] && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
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

    bfs(n, a, start);
    return 0;
}