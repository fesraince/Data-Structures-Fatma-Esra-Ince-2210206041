#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define INF 999999

typedef struct AdjNode {
    int vertex;
    int weight;
    struct AdjNode *next;
} AdjNode;

typedef struct {
    AdjNode *head[MAX_NODES];
    int numNodes;
    int isDirected;
} Graph;

void initGraph(Graph *g, int nodes, int isDirected) {
    g->numNodes = nodes;
    g->isDirected = isDirected;
    for (int i = 0; i < nodes; i++) {
        g->head[i] = NULL;
    }
}

void addEdge(Graph *g, int u, int v, int weight) {
    AdjNode *newNode = (AdjNode*)malloc(sizeof(AdjNode));
    newNode->vertex = v;
    newNode->weight = weight;
    newNode->next = g->head[u];
    g->head[u] = newNode;
    
    if (!g->isDirected) {
        newNode = (AdjNode*)malloc(sizeof(AdjNode));
        newNode->vertex = u;
        newNode->weight = weight;
        newNode->next = g->head[v];
        g->head[v] = newNode;
    }
}

void printGraph(Graph *g) {
    printf("\nGraph Adjacency List:\n");
    for (int i = 0; i < g->numNodes; i++) {
        printf("%d: ", i);
        AdjNode *temp = g->head[i];
        while (temp) {
            printf("%d(%d) -> ", temp->vertex, temp->weight);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

void dfsRecursive(Graph *g, int node, int visited[]) {
    visited[node] = 1;
    printf("%d ", node);
    
    AdjNode *temp = g->head[node];
    while (temp) {
        if (!visited[temp->vertex]) {
            dfsRecursive(g, temp->vertex, visited);
        }
        temp = temp->next;
    }
}

void DFS_Recursive(Graph *g, int start) {
    printf("\nDFS (Rekursif) - Baslangic: %d\n", start);
    printf("Ziyaret Sirasi: ");
    
    int visited[MAX_NODES] = {0};
    dfsRecursive(g, start, visited);
    printf("\n");
}

void DFS_Iterative(Graph *g, int start) {
    printf("\nDFS (Iteratif/Stack) - Baslangic: %d\n", start);
    printf("Ziyaret Sirasi: ");
    
    int visited[MAX_NODES] = {0};
    int stack[MAX_NODES];
    int top = -1;
    
    stack[++top] = start;
    
    while (top >= 0) {
        int node = stack[top--];
        
        if (!visited[node]) {
            visited[node] = 1;
            printf("%d ", node);
            
            AdjNode *temp = g->head[node];
            int neighbors[MAX_NODES];
            int count = 0;
            
            while (temp) {
                if (!visited[temp->vertex]) {
                    neighbors[count++] = temp->vertex;
                }
                temp = temp->next;
            }
            
            for (int i = count - 1; i >= 0; i--) {
                stack[++top] = neighbors[i];
            }
        }
    }
    printf("\n");
}

int dfsPath(Graph *g, int current, int target, int visited[], int path[], int *pathLen) {
    visited[current] = 1;
    path[(*pathLen)++] = current;
    
    if (current == target) {
        return 1;
    }
    
    AdjNode *temp = g->head[current];
    while (temp) {
        if (!visited[temp->vertex]) {
            if (dfsPath(g, temp->vertex, target, visited, path, pathLen)) {
                return 1;
            }
        }
        temp = temp->next;
    }
    
    (*pathLen)--;
    return 0;
}

void findPathDFS(Graph *g, int start, int end) {
    printf("\nDFS ile Yol Bulma: %d -> %d\n", start, end);
    
    int visited[MAX_NODES] = {0};
    int path[MAX_NODES];
    int pathLen = 0;
    
    if (dfsPath(g, start, end, visited, path, &pathLen)) {
        printf("Yol: ");
        for (int i = 0; i < pathLen; i++) {
            printf("%d", path[i]);
            if (i < pathLen - 1) printf(" -> ");
        }
        printf("\n");
    } else {
        printf("Yol bulunamadi!\n");
    }
}

void BFS(Graph *g, int start) {
    printf("\nBFS - Baslangic: %d\n", start);
    printf("Ziyaret Sirasi: ");
    
    int visited[MAX_NODES] = {0};
    int queue[MAX_NODES];
    int front = 0, rear = 0;
    
    queue[rear++] = start;
    visited[start] = 1;
    
    while (front < rear) {
        int node = queue[front++];
        printf("%d ", node);
        
        AdjNode *temp = g->head[node];
        while (temp) {
            if (!visited[temp->vertex]) {
                visited[temp->vertex] = 1;
                queue[rear++] = temp->vertex;
            }
            temp = temp->next;
        }
    }
    printf("\n");
}

void shortestPathBFS(Graph *g, int start, int end) {
    printf("\nBFS ile En Kisa Yol: %d -> %d\n", start, end);
    
    int visited[MAX_NODES] = {0};
    int parent[MAX_NODES];
    int dist[MAX_NODES];
    int queue[MAX_NODES];
    int front = 0, rear = 0;
    
    for (int i = 0; i < g->numNodes; i++) {
        parent[i] = -1;
        dist[i] = INF;
    }
    
    queue[rear++] = start;
    visited[start] = 1;
    dist[start] = 0;
    
    while (front < rear) {
        int node = queue[front++];
        
        if (node == end) break;
        
        AdjNode *temp = g->head[node];
        while (temp) {
            if (!visited[temp->vertex]) {
                visited[temp->vertex] = 1;
                parent[temp->vertex] = node;
                dist[temp->vertex] = dist[node] + 1;
                queue[rear++] = temp->vertex;
            }
            temp = temp->next;
        }
    }
    
    if (dist[end] == INF) {
        printf("Yol bulunamadi!\n");
        return;
    }
    
    int path[MAX_NODES];
    int pathLen = 0;
    int current = end;
    
    while (current != -1) {
        path[pathLen++] = current;
        current = parent[current];
    }
    
    printf("En kisa mesafe: %d\n", dist[end]);
    printf("Yol: ");
    for (int i = pathLen - 1; i >= 0; i--) {
        printf("%d", path[i]);
        if (i > 0) printf(" -> ");
    }
    printf("\n");
}

void BFS_LevelOrder(Graph *g, int start) {
    printf("\nBFS Seviye Sirali - Baslangic: %d\n", start);
    
    int visited[MAX_NODES] = {0};
    int queue[MAX_NODES];
    int front = 0, rear = 0;
    
    queue[rear++] = start;
    visited[start] = 1;
    
    int level = 0;
    
    while (front < rear) {
        int levelSize = rear - front;
        
        printf("Seviye %d: ", level);
        
        for (int i = 0; i < levelSize; i++) {
            int node = queue[front++];
            printf("%d ", node);
            
            AdjNode *temp = g->head[node];
            while (temp) {
                if (!visited[temp->vertex]) {
                    visited[temp->vertex] = 1;
                    queue[rear++] = temp->vertex;
                }
                temp = temp->next;
            }
        }
        
        printf("\n");
        level++;
    }
}

void topologicalSortUtil(Graph *g, int node, int visited[], int stack[], int *stackTop) {
    visited[node] = 1;
    
    AdjNode *temp = g->head[node];
    while (temp) {
        if (!visited[temp->vertex]) {
            topologicalSortUtil(g, temp->vertex, visited, stack, stackTop);
        }
        temp = temp->next;
    }
    
    stack[++(*stackTop)] = node;
}

void topologicalSort(Graph *g) {
    printf("\nTopological Sort (DFS):\n");
    
    int visited[MAX_NODES] = {0};
    int stack[MAX_NODES];
    int stackTop = -1;
    
    for (int i = 0; i < g->numNodes; i++) {
        if (!visited[i]) {
            topologicalSortUtil(g, i, visited, stack, &stackTop);
        }
    }
    
    printf("Sira: ");
    while (stackTop >= 0) {
        printf("%d ", stack[stackTop--]);
    }
    printf("\n");
}

int detectCycleUndirectedUtil(Graph *g, int node, int visited[], int parent) {
    visited[node] = 1;
    
    AdjNode *temp = g->head[node];
    while (temp) {
        if (!visited[temp->vertex]) {
            if (detectCycleUndirectedUtil(g, temp->vertex, visited, node)) {
                return 1;
            }
        } else if (temp->vertex != parent) {
            return 1;
        }
        temp = temp->next;
    }
    
    return 0;
}

int detectCycleUndirected(Graph *g) {
    int visited[MAX_NODES] = {0};
    
    for (int i = 0; i < g->numNodes; i++) {
        if (!visited[i]) {
            if (detectCycleUndirectedUtil(g, i, visited, -1)) {
                return 1;
            }
        }
    }
    
    return 0;
}

int detectCycleDirectedUtil(Graph *g, int node, int color[]) {
    color[node] = 1;
    
    AdjNode *temp = g->head[node];
    while (temp) {
        if (color[temp->vertex] == 1) {
            return 1;
        }
        if (color[temp->vertex] == 0) {
            if (detectCycleDirectedUtil(g, temp->vertex, color)) {
                return 1;
            }
        }
        temp = temp->next;
    }
    
    color[node] = 2;
    return 0;
}

int detectCycleDirected(Graph *g) {
    int color[MAX_NODES] = {0};
    
    for (int i = 0; i < g->numNodes; i++) {
        if (color[i] == 0) {
            if (detectCycleDirectedUtil(g, i, color)) {
                return 1;
            }
        }
    }
    
    return 0;
}

int main() {
    printf("=== DFS ve BFS UYGULAMASI ===\n");
    
    printf("\n========================================");
    printf("\n>>> UNDIRECTED GRAPH\n");
    printf("========================================\n");
    
    Graph g1;
    initGraph(&g1, 8, 0);
    
    addEdge(&g1, 0, 1, 1);
    addEdge(&g1, 0, 2, 1);
    addEdge(&g1, 1, 3, 1);
    addEdge(&g1, 1, 4, 1);
    addEdge(&g1, 2, 5, 1);
    addEdge(&g1, 2, 6, 1);
    addEdge(&g1, 3, 7, 1);
    
    printGraph(&g1);
    
    DFS_Recursive(&g1, 0);
    DFS_Iterative(&g1, 0);
    
    BFS(&g1, 0);
    BFS_LevelOrder(&g1, 0);
    
    findPathDFS(&g1, 0, 7);
    shortestPathBFS(&g1, 0, 7);
    shortestPathBFS(&g1, 4, 5);
    
    printf("\nCycle var mi? %s\n", detectCycleUndirected(&g1) ? "EVET" : "HAYIR");
    
    addEdge(&g1, 3, 4, 1);
    printf("3-4 kenar eklendi.\n");
    printf("Cycle var mi? %s\n", detectCycleUndirected(&g1) ? "EVET" : "HAYIR");
    
    printf("\n========================================");
    printf("\n>>> DIRECTED GRAPH (DAG)\n");
    printf("========================================\n");
    
    Graph g2;
    initGraph(&g2, 6, 1);
    
    addEdge(&g2, 5, 2, 1);
    addEdge(&g2, 5, 0, 1);
    addEdge(&g2, 4, 0, 1);
    addEdge(&g2, 4, 1, 1);
    addEdge(&g2, 2, 3, 1);
    addEdge(&g2, 3, 1, 1);
    
    printGraph(&g2);
    
    DFS_Recursive(&g2, 5);
    BFS(&g2, 5);
    
    topologicalSort(&g2);
    
    printf("\nCycle var mi? %s\n", detectCycleDirected(&g2) ? "EVET" : "HAYIR");
    
    printf("\n1->5 kenar eklendi (cycle olustur).\n");
    addEdge(&g2, 1, 5, 1);
    printf("Cycle var mi? %s\n", detectCycleDirected(&g2) ? "EVET" : "HAYIR");
    
    printf("\n========================================");
    printf("\n>>> FARKLI BASLANGIC NOKTALARI\n");
    printf("========================================\n");
    
    Graph g3;
    initGraph(&g3, 5, 0);
    
    addEdge(&g3, 0, 1, 1);
    addEdge(&g3, 0, 4, 1);
    addEdge(&g3, 1, 2, 1);
    addEdge(&g3, 1, 3, 1);
    addEdge(&g3, 1, 4, 1);
    addEdge(&g3, 2, 3, 1);
    addEdge(&g3, 3, 4, 1);
    
    printGraph(&g3);
    
    for (int i = 0; i < g3.numNodes; i++) {
        printf("\n--- Baslangic: %d ---", i);
        BFS(&g3, i);
    }
    
    return 0;
}
