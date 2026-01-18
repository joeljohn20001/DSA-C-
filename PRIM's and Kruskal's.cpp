#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX 100

// Graph structure
int graph[MAX][MAX];
char animalNames[MAX][50]; // Names of animals
int n; // Number of animals

// Edge structure for Kruskal's algorithm
typedef struct {
    int src, dest, weight;
} Edge;

Edge edges[MAX * MAX];
int edgeCount = 0;

// Union-Find structures for Kruskal's algorithm
int parent[MAX], rank[MAX];

// Validation 
int isValidNumber(const char *input) {
    if (input == NULL || *input == '\0') return 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (!isdigit(input[i])) return 0;
    }
    return atoi(input) > 0;
}

// Find operation in Union-Find
int find(int i) {
    if (parent[i] != i)
        parent[i] = find(parent[i]); // Path compression
    return parent[i];
}

// Union operation in Union-Find
void unionSet(int u, int v) {
    int rootU = find(u);
    int rootV = find(v);

    if (rank[rootU] > rank[rootV]) {
        parent[rootV] = rootU;
    } else if (rank[rootU] < rank[rootV]) {
        parent[rootU] = rootV;
    } else {
        parent[rootV] = rootU;
        rank[rootU]++;
    }
}

// Prim's Algorithm
void primMST() {
    int mst[MAX], key[MAX], visited[MAX];
    int parent[MAX]; // Array to store constructed MST
    int minCost = 0;

    for (int i = 0; i < n; i++) {
        key[i] = INT_MAX;
        visited[i] = 0;
    }

    key[0] = 0;
    parent[0] = -1;

    for (int count = 0; count < n - 1; count++) {
        int u = -1, minKey = INT_MAX;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && key[v] < minKey) {
                minKey = key[v];
                u = v;
            }
        }

        visited[u] = 1;

        for (int v = 0; v < n; v++) {
            if (graph[u][v] && !visited[v] && graph[u][v] < key[v]) {
                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    printf("\nMinimum Spanning Tree using Prim's Algorithm:\n");
    printf("Edge\tWeight\n");
    for (int i = 1; i < n; i++) {
        printf("%s - %s\t%d\n", animalNames[parent[i]], animalNames[i], graph[parent[i]][i]);
        minCost += graph[parent[i]][i];
    }
    printf("Total cost: %d\n", minCost);
}

// Kruskal's Algorithm
int compareEdges(const void *a, const void *b) {
    Edge *edgeA = (Edge *)a;
    Edge *edgeB = (Edge *)b;
    return edgeA->weight - edgeB->weight;
}

void kruskalMST() {
    int mstCost = 0, mstEdges = 0;

    // Initialize Union-Find structures
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        rank[i] = 0;
    }

    qsort(edges, edgeCount, sizeof(Edge), compareEdges);

    printf("\nMinimum Spanning Tree using Kruskal's Algorithm:\n");
    printf("Edge\tWeight\n");

    for (int i = 0; i < edgeCount; i++) {
        int u = edges[i].src;
        int v = edges[i].dest;

        if (find(u) != find(v)) {
            printf("%s - %s\t%d\n", animalNames[u], animalNames[v], edges[i].weight);
            mstCost += edges[i].weight;
            mstEdges++;
            unionSet(u, v);

            if (mstEdges == n - 1) break;
        }
    }
    printf("Total cost: %d\n", mstCost);
}

// Visualize Zoo Interactions (Graph)
void visualizeGraph() {
    printf("\nZoo Interactions (Graph Visualization):\n");
    for (int i = 0; i < n; i++) {
        printf("%s -> ", animalNames[i]);
        for (int j = 0; j < n; j++) {
            if (graph[i][j] > 0) {
                printf("%s(%d) ", animalNames[j], graph[i][j]);
            }
        }
        printf("\n");
    }
}

// Main Program
int main() {
    int choice, valid = 0;
    char temp[20];
    
    while (!valid) {
            printf("Enter the number of Animals in the zoo: ");
            scanf("%s", temp);

            if (isValidNumber(temp)) {
                n = atoi(temp);
                valid = 1;
            } else {
                printf("Invalid Input. Please enter a positive integer.\n");
            }
    }

    printf("Enter the Names of the Animals:\n");
    for (int i = 0; i < n; i++) {
        int isDuplicate;
        do {
            isDuplicate = 0;
            printf("Animal %d: ", i + 1);
            scanf("%s", animalNames[i]);
            
            for (int j = 0; j < i; j++) {
                if (strcmp(animalNames[i], animalNames[j]) == 0) {
                    isDuplicate = 1;
                    printf("Error: Name '%s' is already entered. Please enter a unique name.\n", animalNames[i]);
                    break;
                }
            }
        } while (isDuplicate);
    }

    printf("Enter the adjacency matrix (enter 0 if no interaction exists):\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
            if (graph[i][j] > 0 && i < j) {
                edges[edgeCount++] = (Edge){i, j, graph[i][j]};
            }
        }
    }

    do {
        printf("\nMenu:\n");
        printf("1. Prim's Algorithm (MST)\n");
        printf("2. Kruskal's Algorithm (MST)\n");
        printf("3. Visualize Zoo Interactions\n");
        printf("4. Exit\n");
        valid = 0;

        while (!valid) {
            printf("Enter your choice: ");
            scanf("%s", temp);

            if (isValidNumber(temp)) {
                choice = atoi(temp);
                valid = 1;
            } else {
                printf("Invalid Input. Please enter a positive integer.\n");
            }
        }

        switch (choice) {
        case 1:
            primMST();
            break;
        case 2:
            kruskalMST();
            break;
        case 3:
            visualizeGraph();
            break;
        case 4:
            printf("Exiting program.\n");
            break;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

