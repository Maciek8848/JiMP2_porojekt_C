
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
    
    // Pierwsze przejście - policz krawędzie i wierzchołki
    char nameBuf[100];
    int nodeA, nodeB, maxNode = -1;
    float weight;
    int edgeCount = 0;
    
    while (fscanf(file, "%s %d %d %f", nameBuf, &nodeA, &nodeB, &weight) == 4) {
        nodeA--; nodeB--;  // Zmień indeksowanie z 1 na 0
        edgeCount++;
        if (nodeA > maxNode) maxNode = nodeA;
        if (nodeB > maxNode) maxNode = nodeB;
    }
    
    if (edgeCount == 0 || maxNode < 0) {
        printf("Plik jest pusty lub ma złą formatę\n");
        fclose(file);
        return;
    }
    
    // Zainicjuj graf
    graph->numVertices = maxNode + 1;
    graph->vertices = (struct Vertex*)malloc(graph->numVertices * sizeof(struct Vertex));
    if (graph->vertices == NULL) {
        printf("Błąd alokacji pamięci\n");
        fclose(file);
        return;
    }
    
    // Zainicjuj wierzchołki
    for (int i = 0; i < graph->numVertices; i++) {
        graph->vertices[i].name = '0' + (i < 10 ? i : 'A' + i - 10);
        graph->vertices[i].numEdges = 0;
        graph->vertices[i].edges = (struct Edge*)malloc(edgeCount * sizeof(struct Edge));
    }
    
    // Drugie przejście - wczytaj krawędzie
    rewind(file);
    while (fscanf(file, "%s %d %d %f", nameBuf, &nodeA, &nodeB, &weight) == 4) {
        nodeA--; nodeB--;  // Zmień indeksowanie z 1 na 0
        if (nodeA >= 0 && nodeA < graph->numVertices) {
            struct Edge newEdge;
            newEdge.name = (char*)malloc(strlen(nameBuf) + 1);
            strcpy(newEdge.name, nameBuf);
            newEdge.weight = weight;
            newEdge.A = nodeA;
            newEdge.B = nodeB;
            
            graph->vertices[nodeA].edges[graph->vertices[nodeA].numEdges] = newEdge;
            graph->vertices[nodeA].numEdges++;
            
            printf("Nazwa: %s, A: %d, B: %d, Waga: %f\n", nameBuf, nodeA+1, nodeB+1, weight);
        }
    }
    printf("Wczytano %d wierzchołków\n", graph->numVertices);
    fclose(file);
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
    
    printf("\n--- Wierzchołki ---\n");
    for (int i = 0; i < graph.numVertices; i++) {
        printf("Wierzchołek %d: %d krawędzi\n", i, graph.vertices[i].numEdges);
    }
    
    freeGraph(&graph);
    return 0;
}