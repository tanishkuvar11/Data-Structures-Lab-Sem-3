#include <stdio.h>
#include <stdlib.h>

struct Node {
    int vertex;
    struct Node* next;
};

struct Graph {
    int V;
    struct Node* adj[];
};

struct Node* newNode(int v) {
    struct Node* n = malloc(sizeof(struct Node));
    n->vertex = v;
    n->next = NULL;
    return n;
}

struct Graph* createGraph(int V) {
    struct Graph* g = malloc(sizeof(struct Graph));
    g->V = V;
    g->adj = malloc(V * sizeof(struct Node*));
    for (int i = 0; i < V; i++)
        g->adj[i] = NULL;
    return g;
}

void addEdge(struct Graph* g, int u, int v, int type) {
    struct Node* n = newNode(v);
    n->next = g->adj[u];
    g->adj[u] = n;
    if (type == 2) { // Undirected
        n = newNode(u);
        n->next = g->adj[v];
        g->adj[v] = n;
    }
}

void printGraph(struct Graph* g) {
    for (int i = 0; i < g->V; i++) {
        printf("Vertex %d:", i);
        struct Node* temp = g->adj[i];
        while (temp) {
            printf(" -> %d", temp->vertex);
            temp = temp->next;
        }
        printf("\n");
    }
}

int main() {
    int V, E, u, v, type;
    printf("Enter 1 for Directed, 2 for Undirected: ");
    scanf("%d", &type);
    printf("Enter vertices and edges: ");
    scanf("%d %d", &V, &E);
    struct Graph* g = createGraph(V);

    for (int i = 0; i < E; i++) {
        printf("Enter edge (u v): ");
        scanf("%d %d", &u, &v);
        addEdge(g, u, v, type);
    }

    printGraph(g);
    return 0;
}
