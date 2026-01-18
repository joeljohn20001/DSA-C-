#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Node structure for adjacency list
typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

// Graph structure
typedef struct Graph {
    int numVertices;
    Node** adjLists;
    bool* visited;
} Graph;

// Queue structure for BFT
typedef struct Queue {
    int items[100];
    int front;
    int rear;
} Queue;

// Function to create a new node
Node* createNode(int vertex) {
    Node* newNode = malloc(sizeof(Node));
    newNode->vertex = vertex;
    newNode->next = NULL;
    return newNode;
}

// Function to create a graph
Graph* createGraph(int vertices) {
    Graph* graph = malloc(sizeof(Graph));
    graph->numVertices = vertices;
    graph->adjLists = malloc(vertices * sizeof(Node*));
    graph->visited = malloc(vertices * sizeof(bool));

    for (int i = 0; i < vertices; i++) {
        graph->adjLists[i] = NULL;
        graph->visited[i] = false;
    }

    return graph;
}

// Add edge
void addEdge(Graph* graph, int src, int dest) {
    Node* newNode = createNode(dest);
    newNode->next = graph->adjLists[src];
    graph->adjLists[src] = newNode;

    // Add edge for undirected graph
    newNode = createNode(src);
    newNode->next = graph->adjLists[dest];
    graph->adjLists[dest] = newNode;
}

// Queue operations for BFT
Queue* createQueue() {
    Queue* q = malloc(sizeof(Queue));
    q->front = -1;
    q->rear = -1;
    return q;
}

bool isEmpty(Queue* q) {
    return q->rear == -1;
}

void enqueue(Queue* q, int value) {
    if (q->rear == 99) {
        printf("Queue is full\n");
        return;
    }
    if (q->front == -1) q->front = 0;
    q->rear++;
    q->items[q->rear] = value;
}

int dequeue(Queue* q) {
    int item;
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    item = q->items[q->front];
    q->front++;
    if (q->front > q->rear) {
        q->front = q->rear = -1;
    }
    return item;
}

// Breadth-First Traversal
bool bfs(Graph* graph, int startVertex, int searchVertex) {
    Queue* q = createQueue();
    graph->visited[startVertex] = true;
    enqueue(q, startVertex);

    printf("BFT Path: ");
    while (!isEmpty(q)) {
        int currentVertex = dequeue(q);
        printf("%d ", currentVertex);

        if (currentVertex == searchVertex) {
            printf("\n");
            return true;
        }

        Node* temp = graph->adjLists[currentVertex];
        while (temp) {
            int adjVertex = temp->vertex;
            if (!graph->visited[adjVertex]) {
                graph->visited[adjVertex] = true;
                enqueue(q, adjVertex);
            }
            temp = temp->next;
        }
    }
    printf("\n");
    return false;
}

// Depth-First Traversal
bool dfs(Graph* graph, int startVertex, int searchVertex) {
    graph->visited[startVertex] = true;
    printf("%d ", startVertex);

    if (startVertex == searchVertex) {
        return true;
    }

    Node* temp = graph->adjLists[startVertex];
    while (temp) {
        int adjVertex = temp->vertex;
        if (!graph->visited[adjVertex]) {
            if (dfs(graph, adjVertex, searchVertex)) {
                return true;
            }
        }
        temp = temp->next;
    }
    return false;
}

// Main function
int main() {
    int vertices, edges;
    printf("Enter the number of vertices: ");
    scanf("%d", &vertices);

    Graph* graph = createGraph(vertices);

    printf("Enter the number of edges: ");
    scanf("%d", &edges);

    printf("Enter edges (format: src dest):\n");
    for (int i = 0; i < edges; i++) {
        int src, dest;
        scanf("%d %d", &src, &dest);
        addEdge(graph, src, dest);
    }

    int startVertex, searchVertex;
    printf("Enter the starting vertex: ");
    scanf("%d", &startVertex);

    printf("Enter the vertex to search for: ");
    scanf("%d", &searchVertex);

    // Perform BFT
    for (int i = 0; i < vertices; i++) graph->visited[i] = false;
    bool foundBFT = bfs(graph, startVertex, searchVertex);
    if (foundBFT) {
        printf("Vertex %d found using BFT!\n", searchVertex);
    } else {
        printf("Vertex %d not found using BFT.\n", searchVertex);
    }

    // Perform DFT
    for (int i = 0; i < vertices; i++) graph->visited[i] = false;
    printf("\nDFT Path: ");
    bool foundDFT = dfs(graph, startVertex, searchVertex);
    printf("\n");
    if (foundDFT) {
        printf("Vertex %d found using DFT!\n", searchVertex);
    } else {
        printf("Vertex %d not found using DFT.\n", searchVertex);
    }

    return 0;
}
