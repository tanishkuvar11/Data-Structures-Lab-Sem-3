#include <stdio.h>

void printMatrix(int n, int a[10][10]) {
    printf("Adjacency Matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", a[i][j]);
        printf("\n");
    }
}

int main() {
    int n, e, a[10][10] = {0}, u, v, type;
    printf("Enter 1 for Directed, 2 for Undirected: ");
    scanf("%d", &type);
    printf("Enter number of vertices and edges: ");
    scanf("%d %d", &n, &e);

    for (int i = 0; i < e; i++) {
        printf("Enter edge (u v): ");
        scanf("%d %d", &u, &v);
        a[u][v] = 1;
        if (type == 2) a[v][u] = 1;
    }

    printMatrix(n, a);
    return 0;
}