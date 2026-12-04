#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CITIES 50
#define NAME_LEN 50

typedef struct AdjNode {
    int dest;
    int distance;
    struct AdjNode* next;
} AdjNode;

typedef struct Graph {
    int numCities;
    char cityNames[MAX_CITIES][NAME_LEN];
    AdjNode* adjLists[MAX_CITIES];
} Graph;

AdjNode* createAdjNode(int dest, int distance) {
    AdjNode* newNode = (AdjNode*)malloc(sizeof(AdjNode));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->dest = dest;
    newNode->distance = distance;
    newNode->next = NULL;
    return newNode;
}

Graph* createGraph() {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    if (!graph) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    graph->numCities = 0;
    for (int i = 0; i < MAX_CITIES; i++) {
        graph->adjLists[i] = NULL;
    }
    return graph;
}

int findCityIndex(Graph* graph, const char* name) {
    for (int i = 0; i < graph->numCities; i++) {
        if (strcmp(graph->cityNames[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

void addCity(Graph* graph, const char* name) {
    if (graph->numCities >= MAX_CITIES) {
        printf("Maximum city limit reached!\n");
        return;
    }
    if (findCityIndex(graph, name) != -1) {
        printf("City '%s' already exists.\n", name);
        return;
    }
    strncpy(graph->cityNames[graph->numCities], name, NAME_LEN - 1);
    graph->cityNames[graph->numCities][NAME_LEN - 1] = '\0';
    graph->numCities++;
    printf("Added city: %s (ID: %d)\n", name, graph->numCities - 1);
}

void addRoad(Graph* graph, const char* srcName, const char* destName, int distance, int bidirectional) {
    int src = findCityIndex(graph, srcName);
    int dest = findCityIndex(graph, destName);

    if (src == -1 || dest == -1) {
        printf("One or both cities not found! Add cities first.\n");
        return;
    }
    if (src == dest) {
        printf("Source and destination cannot be the same.\n");
        return;
    }

    AdjNode* node1 = createAdjNode(dest, distance);
    node1->next = graph->adjLists[src];
    graph->adjLists[src] = node1;

    if (bidirectional) {
        AdjNode* node2 = createAdjNode(src, distance);
        node2->next = graph->adjLists[dest];
        graph->adjLists[dest] = node2;
    }
    printf("Road added between %s and %s (%d km).\n", srcName, destName, distance);
}

void displayNetwork(Graph* graph) {
    if (graph->numCities == 0) {
        printf("No cities in the road network.\n");
        return;
    }
    printf("\n--- Road Network (Adjacency List) ---\n");
    for (int i = 0; i < graph->numCities; i++) {
        printf("[%d] %s", i, graph->cityNames[i]);
        AdjNode* temp = graph->adjLists[i];
        if (!temp) {
            printf(" -> No outgoing roads");
        }
        while (temp) {
            printf(" -> %s (%d km)", graph->cityNames[temp->dest], temp->distance);
            temp = temp->next;
        }
        printf("\n");
    }
}

void bfsExplore(Graph* graph, int start) {
    int visited[MAX_CITIES] = {0};
    int queue[MAX_CITIES];
    int front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    printf("\nBFS Route Exploration from %s: ", graph->cityNames[start]);
    while (front < rear) {
        int curr = queue[front++];
        printf("%s", graph->cityNames[curr]);
        if (front < rear) printf(" -> ");

        AdjNode* temp = graph->adjLists[curr];
        while (temp) {
            if (!visited[temp->dest]) {
                visited[temp->dest] = 1;
                queue[rear++] = temp->dest;
            }
            temp = temp->next;
        }
    }
    printf("\n");
}

void dfsUtil(Graph* graph, int curr, int visited[], int* isFirst) {
    visited[curr] = 1;
    if (!(*isFirst)) {
        printf(" -> ");
    }
    printf("%s", graph->cityNames[curr]);
    *isFirst = 0;

    AdjNode* temp = graph->adjLists[curr];
    while (temp) {
        if (!visited[temp->dest]) {
            dfsUtil(graph, temp->dest, visited, isFirst);
        }
        temp = temp->next;
    }
}

void dfsExplore(Graph* graph, int start) {
    int visited[MAX_CITIES] = {0};
    int isFirst = 1;
    printf("\nDFS Route Exploration from %s: ", graph->cityNames[start]);
    dfsUtil(graph, start, visited, &isFirst);
    printf("\n");
}

int canReach(Graph* graph, int src, int dest, int visited[]) {
    if (src == dest) return 1;
    visited[src] = 1;

    AdjNode* temp = graph->adjLists[src];
    while (temp) {
        if (!visited[temp->dest]) {
            if (canReach(graph, temp->dest, dest, visited)) {
                return 1;
            }
        }
        temp = temp->next;
    }
    return 0;
}

void checkPath(Graph* graph, const char* srcName, const char* destName) {
    int src = findCityIndex(graph, srcName);
    int dest = findCityIndex(graph, destName);
    if (src == -1 || dest == -1) {
        printf("City not found!\n");
        return;
    }
    int visited[MAX_CITIES] = {0};
    if (canReach(graph, src, dest, visited)) {
        printf("Connectivity Result: A road path EXISTS from %s to %s.\n", srcName, destName);
    } else {
        printf("Connectivity Result: NO road path exists from %s to %s.\n", srcName, destName);
    }
}

void checkOverallConnectivity(Graph* graph) {
    if (graph->numCities == 0) {
        printf("Graph is empty.\n");
        return;
    }
    int visited[MAX_CITIES] = {0};
    int dummy = 1;
    printf("Reachable from %s: ", graph->cityNames[0]);
    dfsUtil(graph, 0, visited, &dummy);
    printf("\n");

    int allConnected = 1;
    for (int i = 0; i < graph->numCities; i++) {
        if (!visited[i]) {
            allConnected = 0;
            break;
        }
    }

    if (allConnected) {
        printf("All %d cities are reachable from %s.\n", graph->numCities, graph->cityNames[0]);
    } else {
        printf("Warning: Network is NOT fully reachable from %s. Some cities are isolated/disconnected.\n",
               graph->cityNames[0]);
    }
}

void freeGraph(Graph* graph) {
    for (int i = 0; i < graph->numCities; i++) {
        AdjNode* temp = graph->adjLists[i];
        while (temp) {
            AdjNode* next = temp->next;
            free(temp);
            temp = next;
        }
    }
    free(graph);
}

void loadSampleData(Graph* graph) {
    addCity(graph, "Jaipur");
    addCity(graph, "Ajmer");
    addCity(graph, "Udaipur");
    addCity(graph, "Kota");
    addCity(graph, "Jodhpur");

    addRoad(graph, "Jaipur", "Ajmer", 135, 1);
    addRoad(graph, "Jaipur", "Kota", 250, 1);
    addRoad(graph, "Ajmer", "Udaipur", 265, 1);
    addRoad(graph, "Ajmer", "Jodhpur", 200, 1);
    addRoad(graph, "Udaipur", "Kota", 280, 1);
}

int main() {
    Graph* graph = createGraph();
    int choice;
    char city1[NAME_LEN], city2[NAME_LEN];
    int dist, bidir, startIdx;

    loadSampleData(graph);

    while (1) {
        printf("\n=== Road Connectivity & Route Explorer ===\n");
        printf("1. Add City\n");
        printf("2. Add Road\n");
        printf("3. Display Road Network (Adjacency List)\n");
        printf("4. Explore Routes using BFS\n");
        printf("5. Explore Routes using DFS\n");
        printf("6. Check Connectivity Between Two Cities\n");
        printf("7. Check Network Reachability from First City\n");
        printf("8. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input! Enter a number.\n");
            continue;
        }
        getchar(); // newline clear karne ke liye

        switch (choice) {
            case 1:
                printf("Enter city name: ");
                fgets(city1, NAME_LEN, stdin);
                city1[strcspn(city1, "\n")] = 0;
                addCity(graph, city1);
                break;
            case 2:
                printf("Enter source city: ");
                fgets(city1, NAME_LEN, stdin);
                city1[strcspn(city1, "\n")] = 0;
                printf("Enter destination city: ");
                fgets(city2, NAME_LEN, stdin);
                city2[strcspn(city2, "\n")] = 0;
                printf("Enter distance (km): ");
                scanf("%d", &dist);
                printf("Is road two-way/bidirectional? (1 = Yes, 0 = No): ");
                scanf("%d", &bidir);
                getchar();
                addRoad(graph, city1, city2, dist, bidir);
                break;
            case 3:
                displayNetwork(graph);
                break;
            case 4:
                printf("Enter starting city name for BFS: ");
                fgets(city1, NAME_LEN, stdin);
                city1[strcspn(city1, "\n")] = 0;
                startIdx = findCityIndex(graph, city1);
                if (startIdx == -1) printf("City not found!\n");
                else bfsExplore(graph, startIdx);
                break;
            case 5:
                printf("Enter starting city name for DFS: ");
                fgets(city1, NAME_LEN, stdin);
                city1[strcspn(city1, "\n")] = 0;
                startIdx = findCityIndex(graph, city1);
                if (startIdx == -1) printf("City not found!\n");
                else dfsExplore(graph, startIdx);
                break;
            case 6:
                printf("Enter source city: ");
                fgets(city1, NAME_LEN, stdin);
                city1[strcspn(city1, "\n")] = 0;
                printf("Enter destination city: ");
                fgets(city2, NAME_LEN, stdin);
                city2[strcspn(city2, "\n")] = 0;
                checkPath(graph, city1, city2);
                break;
            case 7:
                checkOverallConnectivity(graph);
                break;
            case 8:
                freeGraph(graph);
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}