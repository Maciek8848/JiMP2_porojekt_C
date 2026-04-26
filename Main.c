
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Edge
{
    char* name;
    float weight;
    int A;
    int B;
};
struct Vertex
{
    char name;
    struct Edge* edges;
    float x;
    float y;
    int numEdges;
};
struct Graph
{
    struct Vertex* vertices;
    int numVertices;
};
void loadGraphFromFile(char* filename, struct Graph* graph){
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Błąd przy odtwieraniu pliku: %s\n", filename);
        return;
    }
    
    char nameBuf[100];
    int nodeA, nodeB, weight;
    struct Edge* tempEdges = (struct Edge*)malloc(100 * sizeof(struct Edge));
    int tempCapacity = 100;
    int edgeCount = 0;
    int maxNode = -1;
    
    // Wczytaj wszystkie krawędzie
    while (fscanf(file, "%s %d %d %f", nameBuf, &nodeA, &nodeB, &weight) == 4) {
        nodeA--; nodeB--;
        
        if (edgeCount >= tempCapacity) {
            tempCapacity *= 2;
            tempEdges = (struct Edge*)realloc(tempEdges, tempCapacity * sizeof(struct Edge));
        }
        
        tempEdges[edgeCount].name = (char*)malloc(strlen(nameBuf) + 1);
        strcpy(tempEdges[edgeCount].name, nameBuf);
        tempEdges[edgeCount].weight = weight;
        tempEdges[edgeCount].A = nodeA;
        tempEdges[edgeCount].B = nodeB;
        
        if (nodeA > maxNode) maxNode = nodeA;
        if (nodeB > maxNode) maxNode = nodeB;
        
        printf("Nazwa: %s, A: %d, B: %d, Waga: %f\n", nameBuf, nodeA+1, nodeB+1, weight);
        edgeCount++;
    }
    
    fclose(file);
    
    // Teraz alokuj strukturę grafu na podstawie wczytanych danych
    graph->numVertices = maxNode + 1;
    graph->vertices = (struct Vertex*)malloc(graph->numVertices * sizeof(struct Vertex));
    
    for (int i = 0; i < graph->numVertices; i++) {
        graph->vertices[i].name = '0' + (i < 10 ? i : 'A' + i - 10);
        graph->vertices[i].numEdges = 0;
        graph->vertices[i].edges = (struct Edge*)malloc(edgeCount * sizeof(struct Edge));
    }
    
    // Przypisz krawędzie do wierzchołków
    for (int i = 0; i < edgeCount; i++) {
        int idx = tempEdges[i].A;
        graph->vertices[idx].edges[graph->vertices[idx].numEdges] = tempEdges[i];
        graph->vertices[idx].numEdges++;
    }
    
    free(tempEdges);
    printf("Wczytano %d wierzchołków\n", graph->numVertices);
}
    


void freeGraph(struct Graph* graph) {
    for (int i = 0; i < graph->numVertices; i++) {
        for (int j = 0; j < graph->vertices[i].numEdges; j++) {
            free(graph->vertices[i].edges[j].name);
        }
        free(graph->vertices[i].edges);
    }
    free(graph->vertices);
}

int main() {
    struct Graph graph = {NULL, 0};
    loadGraphFromFile("input.txt", &graph);
    
    freeGraph(&graph);
    return 0;
}