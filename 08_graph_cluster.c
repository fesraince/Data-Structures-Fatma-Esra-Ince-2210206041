#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100

typedef struct {
    int matrix[MAX_NODES][MAX_NODES];
    int numNodes;
} GraphMatrix;

void initGraphMatrix(GraphMatrix *g, int nodes) {
    g->numNodes = nodes;
    for (int i = 0; i < nodes; i++) {
        for (int j = 0; j < nodes; j++) {
            g->matrix[i][j] = 0;
        }
    }
}

void addEdgeMatrix(GraphMatrix *g, int u, int v) {
    if (u < g->numNodes && v < g->numNodes) {
        g->matrix[u][v] = 1;
        g->matrix[v][u] = 1;
    }
}

void printGraphMatrix(GraphMatrix *g) {
    printf("\nAdjacency Matrix:\n   ");
    for (int i = 0; i < g->numNodes; i++) {
        printf("%2d ", i);
    }
    printf("\n   ");
    for (int i = 0; i < g->numNodes; i++) {
        printf("---");
    }
    printf("\n");
    
    for (int i = 0; i < g->numNodes; i++) {
        printf("%2d| ", i);
        for (int j = 0; j < g->numNodes; j++) {
            printf("%2d ", g->matrix[i][j]);
        }
        printf("\n");
    }
}

void dfsCluster(GraphMatrix *g, int node, int visited[], int cluster[], int *clusterSize) {
    visited[node] = 1;
    cluster[(*clusterSize)++] = node;
    
    for (int i = 0; i < g->numNodes; i++) {
        if (g->matrix[node][i] == 1 && !visited[i]) {
            dfsCluster(g, i, visited, cluster, clusterSize);
        }
    }
}

int findAllClusters(GraphMatrix *g, int clusters[][MAX_NODES], int clusterSizes[]) {
    int visited[MAX_NODES] = {0};
    int numClusters = 0;
    
    for (int i = 0; i < g->numNodes; i++) {
        if (!visited[i]) {
            clusterSizes[numClusters] = 0;
            dfsCluster(g, i, visited, clusters[numClusters], &clusterSizes[numClusters]);
            numClusters++;
        }
    }
    
    return numClusters;
}

void printClusters(int clusters[][MAX_NODES], int clusterSizes[], int numClusters) {
    printf("\n=== BULUNAN CLUSTER'LAR ===\n");
    printf("Toplam cluster sayisi: %d\n\n", numClusters);
    
    for (int i = 0; i < numClusters; i++) {
        printf("Cluster %d (boyut: %d): { ", i + 1, clusterSizes[i]);
        for (int j = 0; j < clusterSizes[i]; j++) {
            printf("%d", clusters[i][j]);
            if (j < clusterSizes[i] - 1) printf(", ");
        }
        printf(" }\n");
    }
}

int parent[MAX_NODES];
int rank_arr[MAX_NODES];

void initUnionFind(int n) {
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        rank_arr[i] = 0;
    }
}

int find(int x) {
    if (parent[x] != x) {
        parent[x] = find(parent[x]);
    }
    return parent[x];
}

void unionSets(int x, int y) {
    int rootX = find(x);
    int rootY = find(y);
    
    if (rootX == rootY) return;
    
    if (rank_arr[rootX] < rank_arr[rootY]) {
        parent[rootX] = rootY;
    } else if (rank_arr[rootX] > rank_arr[rootY]) {
        parent[rootY] = rootX;
    } else {
        parent[rootY] = rootX;
        rank_arr[rootX]++;
    }
}

int findClustersUnionFind(GraphMatrix *g, int clusters[][MAX_NODES], int clusterSizes[]) {
    initUnionFind(g->numNodes);
    
    for (int i = 0; i < g->numNodes; i++) {
        for (int j = i + 1; j < g->numNodes; j++) {
            if (g->matrix[i][j] == 1) {
                unionSets(i, j);
            }
        }
    }
    
    int rootToCluster[MAX_NODES];
    int numClusters = 0;
    
    for (int i = 0; i < g->numNodes; i++) {
        rootToCluster[i] = -1;
        clusterSizes[i] = 0;
    }
    
    for (int i = 0; i < g->numNodes; i++) {
        int root = find(i);
        if (rootToCluster[root] == -1) {
            rootToCluster[root] = numClusters++;
        }
        int clusterIdx = rootToCluster[root];
        clusters[clusterIdx][clusterSizes[clusterIdx]++] = i;
    }
    
    return numClusters;
}

void bfsCluster(GraphMatrix *g, int start, int visited[], int cluster[], int *clusterSize) {
    int queue[MAX_NODES];
    int front = 0, rear = 0;
    
    queue[rear++] = start;
    visited[start] = 1;
    
    while (front < rear) {
        int node = queue[front++];
        cluster[(*clusterSize)++] = node;
        
        for (int i = 0; i < g->numNodes; i++) {
            if (g->matrix[node][i] == 1 && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
}

int findClustersBFS(GraphMatrix *g, int clusters[][MAX_NODES], int clusterSizes[]) {
    int visited[MAX_NODES] = {0};
    int numClusters = 0;
    
    for (int i = 0; i < g->numNodes; i++) {
        if (!visited[i]) {
            clusterSizes[numClusters] = 0;
            bfsCluster(g, i, visited, clusters[numClusters], &clusterSizes[numClusters]);
            numClusters++;
        }
    }
    
    return numClusters;
}

typedef struct AdjNode {
    int vertex;
    struct AdjNode *next;
} AdjNode;

typedef struct {
    AdjNode *head[MAX_NODES];
    int numNodes;
} GraphList;

void initGraphList(GraphList *g, int nodes) {
    g->numNodes = nodes;
    for (int i = 0; i < nodes; i++) {
        g->head[i] = NULL;
    }
}

void addEdgeList(GraphList *g, int u, int v) {
    AdjNode *newNode = (AdjNode*)malloc(sizeof(AdjNode));
    newNode->vertex = v;
    newNode->next = g->head[u];
    g->head[u] = newNode;
    
    newNode = (AdjNode*)malloc(sizeof(AdjNode));
    newNode->vertex = u;
    newNode->next = g->head[v];
    g->head[v] = newNode;
}

void printGraphList(GraphList *g) {
    printf("\nAdjacency List:\n");
    for (int i = 0; i < g->numNodes; i++) {
        printf("%d: ", i);
        AdjNode *temp = g->head[i];
        while (temp) {
            printf("%d -> ", temp->vertex);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

void dfsClusterList(GraphList *g, int node, int visited[], int cluster[], int *clusterSize) {
    visited[node] = 1;
    cluster[(*clusterSize)++] = node;
    
    AdjNode *temp = g->head[node];
    while (temp) {
        if (!visited[temp->vertex]) {
            dfsClusterList(g, temp->vertex, visited, cluster, clusterSize);
        }
        temp = temp->next;
    }
}

int findClustersFromList(GraphList *g, int clusters[][MAX_NODES], int clusterSizes[]) {
    int visited[MAX_NODES] = {0};
    int numClusters = 0;
    
    for (int i = 0; i < g->numNodes; i++) {
        if (!visited[i]) {
            clusterSizes[numClusters] = 0;
            dfsClusterList(g, i, visited, clusters[numClusters], &clusterSizes[numClusters]);
            numClusters++;
        }
    }
    
    return numClusters;
}

typedef struct {
    int u, v;
} Edge;

typedef struct {
    Edge edges[MAX_NODES * MAX_NODES];
    int numEdges;
    int numNodes;
} GraphEdgeList;

void initGraphEdgeList(GraphEdgeList *g, int nodes) {
    g->numEdges = 0;
    g->numNodes = nodes;
}

void addEdgeEdgeList(GraphEdgeList *g, int u, int v) {
    g->edges[g->numEdges].u = u;
    g->edges[g->numEdges].v = v;
    g->numEdges++;
}

void printGraphEdgeList(GraphEdgeList *g) {
    printf("\nEdge List:\n");
    for (int i = 0; i < g->numEdges; i++) {
        printf("(%d, %d)\n", g->edges[i].u, g->edges[i].v);
    }
}

int findClustersFromEdgeList(GraphEdgeList *g, int clusters[][MAX_NODES], int clusterSizes[]) {
    initUnionFind(g->numNodes);
    
    for (int i = 0; i < g->numEdges; i++) {
        unionSets(g->edges[i].u, g->edges[i].v);
    }
    
    int rootToCluster[MAX_NODES];
    int numClusters = 0;
    
    for (int i = 0; i < g->numNodes; i++) {
        rootToCluster[i] = -1;
        clusterSizes[i] = 0;
    }
    
    for (int i = 0; i < g->numNodes; i++) {
        int root = find(i);
        if (rootToCluster[root] == -1) {
            rootToCluster[root] = numClusters++;
        }
        int clusterIdx = rootToCluster[root];
        clusters[clusterIdx][clusterSizes[clusterIdx]++] = i;
    }
    
    return numClusters;
}

void visualizeClusters(GraphMatrix *g, int clusters[][MAX_NODES], int clusterSizes[], int numClusters) {
    printf("\n=== CLUSTER GORSELLEISTIRMESI ===\n");
    
    int nodeColors[MAX_NODES];
    for (int c = 0; c < numClusters; c++) {
        for (int i = 0; i < clusterSizes[c]; i++) {
            nodeColors[clusters[c][i]] = c;
        }
    }
    
    char symbols[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    
    printf("\nNode-Cluster Eslemesi:\n");
    for (int i = 0; i < g->numNodes; i++) {
        printf("Node %d -> Cluster %c\n", i, symbols[nodeColors[i]]);
    }
    
    printf("\nCluster Icerikleri:\n");
    for (int c = 0; c < numClusters; c++) {
        printf("Cluster %c: ", symbols[c]);
        for (int i = 0; i < clusterSizes[c]; i++) {
            printf("[%d]", clusters[c][i]);
            
            int node = clusters[c][i];
            printf("(");
            int first = 1;
            for (int j = 0; j < g->numNodes; j++) {
                if (g->matrix[node][j] == 1) {
                    if (!first) printf(",");
                    printf("%d", j);
                    first = 0;
                }
            }
            printf(") ");
        }
        printf("\n");
    }
}

int main() {
    printf("=== GRAPH'DA CLUSTER CIKARMA ===\n");
    
    printf("\n--- ORNEK 1: Baglantisiz Graf ---\n");
    GraphMatrix g1;
    initGraphMatrix(&g1, 9);
    
    addEdgeMatrix(&g1, 0, 1);
    addEdgeMatrix(&g1, 1, 2);
    addEdgeMatrix(&g1, 0, 2);
    
    addEdgeMatrix(&g1, 3, 4);
    addEdgeMatrix(&g1, 4, 5);
    
    addEdgeMatrix(&g1, 6, 7);
    addEdgeMatrix(&g1, 7, 8);
    addEdgeMatrix(&g1, 6, 8);
    
    printGraphMatrix(&g1);
    
    int clusters[MAX_NODES][MAX_NODES];
    int clusterSizes[MAX_NODES];
    
    printf("\n>> DFS ile Cluster Bulma:\n");
    int numClusters = findAllClusters(&g1, clusters, clusterSizes);
    printClusters(clusters, clusterSizes, numClusters);
    visualizeClusters(&g1, clusters, clusterSizes, numClusters);
    
    printf("\n>> BFS ile Cluster Bulma:\n");
    numClusters = findClustersBFS(&g1, clusters, clusterSizes);
    printClusters(clusters, clusterSizes, numClusters);
    
    printf("\n>> Union-Find ile Cluster Bulma:\n");
    numClusters = findClustersUnionFind(&g1, clusters, clusterSizes);
    printClusters(clusters, clusterSizes, numClusters);
    
    printf("\n--- ORNEK 2: Tek Bagli Graf ---\n");
    GraphMatrix g2;
    initGraphMatrix(&g2, 6);
    
    addEdgeMatrix(&g2, 0, 1);
    addEdgeMatrix(&g2, 1, 2);
    addEdgeMatrix(&g2, 2, 3);
    addEdgeMatrix(&g2, 3, 4);
    addEdgeMatrix(&g2, 4, 5);
    addEdgeMatrix(&g2, 5, 0);
    
    printGraphMatrix(&g2);
    
    numClusters = findAllClusters(&g2, clusters, clusterSizes);
    printClusters(clusters, clusterSizes, numClusters);
    
    printf("\n--- ORNEK 3: Izole Node'lar ---\n");
    GraphMatrix g3;
    initGraphMatrix(&g3, 7);
    
    addEdgeMatrix(&g3, 0, 1);
    addEdgeMatrix(&g3, 2, 3);
    
    printGraphMatrix(&g3);
    
    numClusters = findAllClusters(&g3, clusters, clusterSizes);
    printClusters(clusters, clusterSizes, numClusters);
    
    printf("\n--- ADJACENCY LIST ORNEGI ---\n");
    GraphList gl;
    initGraphList(&gl, 6);
    
    addEdgeList(&gl, 0, 1);
    addEdgeList(&gl, 0, 2);
    addEdgeList(&gl, 3, 4);
    addEdgeList(&gl, 4, 5);
    
    printGraphList(&gl);
    
    numClusters = findClustersFromList(&gl, clusters, clusterSizes);
    printClusters(clusters, clusterSizes, numClusters);
    
    printf("\n--- EDGE LIST ORNEGI ---\n");
    GraphEdgeList ge;
    initGraphEdgeList(&ge, 8);
    
    addEdgeEdgeList(&ge, 0, 1);
    addEdgeEdgeList(&ge, 1, 2);
    addEdgeEdgeList(&ge, 3, 4);
    addEdgeEdgeList(&ge, 5, 6);
    addEdgeEdgeList(&ge, 6, 7);
    
    printGraphEdgeList(&ge);
    
    numClusters = findClustersFromEdgeList(&ge, clusters, clusterSizes);
    printClusters(clusters, clusterSizes, numClusters);
    
    return 0;
}
