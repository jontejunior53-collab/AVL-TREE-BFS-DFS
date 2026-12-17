#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct AdjNode {
    int vertex;
    struct AdjNode *next;
} AdjNode;

typedef struct {
    int V;
    AdjNode *adj[MAX];
} Graph;

Graph *createGraph(int V) {
    Graph *g = (Graph *)malloc(sizeof(Graph));
    g->V = V;
    for (int i = 0; i < V; i++) g->adj[i] = NULL;
    return g;
}

void addEdge(Graph *g, int u, int v) {
    AdjNode *a = (AdjNode *)malloc(sizeof(AdjNode));
    a->vertex = v; a->next = g->adj[u]; g->adj[u] = a;
    AdjNode *b = (AdjNode *)malloc(sizeof(AdjNode));
    b->vertex = u; b->next = g->adj[v]; g->adj[v] = b;
}

void BFS(Graph *g, int start) {
    int visited[MAX] = {0};
    int queue[MAX], front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    printf("BFS: ");
    while (front < rear) {
        int v = queue[front++];
        printf("%d ", v);
        for (AdjNode *p = g->adj[v]; p; p = p->next) {
            if (!visited[p->vertex]) {
                visited[p->vertex] = 1;
                queue[rear++] = p->vertex;
            }
        }
    }
    printf("\n");
}

void dfsUtil(Graph *g, int v, int visited[]) {
    visited[v] = 1;
    printf("%d ", v);
    for (AdjNode *p = g->adj[v]; p; p = p->next)
        if (!visited[p->vertex])
            dfsUtil(g, p->vertex, visited);
}

void DFS(Graph *g, int start) {
    int visited[MAX] = {0};
    printf("DFS (recursive): ");
    dfsUtil(g, start, visited);
    printf("\n");
}

void DFSIterative(Graph *g, int start) {
    int visited[MAX] = {0};
    int stack[MAX * MAX], top = -1;

    stack[++top] = start;
    printf("DFS (iterative): ");
    while (top >= 0) {
        int v = stack[top--];
        if (visited[v]) continue;
        visited[v] = 1;
        printf("%d ", v);
        for (AdjNode *p = g->adj[v]; p; p = p->next)
            if (!visited[p->vertex])
                stack[++top] = p->vertex;
    }
    printf("\n");
}

void freeGraph(Graph *g) {
    for (int i = 0; i < g->V; i++) {
        AdjNode *p = g->adj[i];
        while (p) { AdjNode *t = p; p = p->next; free(t); }
    }
    free(g);
}

int main(void) {
    int V, E, u, v, start;

    printf("Enter number of vertices: ");
    scanf("%d", &V);
    printf("Enter number of edges: ");
    scanf("%d", &E);

    Graph *g = createGraph(V);
    printf("Enter each edge as 'u v' (vertices 0 to %d):\n", V - 1);
    for (int i = 0; i < E; i++) {
        scanf("%d %d", &u, &v);
        addEdge(g, u, v);
    }

    printf("Enter start vertex: ");
    scanf("%d", &start);

    BFS(g, start);
    DFS(g, start);
    DFSIterative(g, start);

    freeGraph(g);
    return 0;
}
