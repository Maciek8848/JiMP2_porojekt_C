#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Edge {
    char* name;
    float weight;
    int A, B;
};
struct Vertex {
    char name;
    struct Edge* edges;
    float x, y;
    int numEdges;
};
struct Graph {
    struct Vertex* vertices;
    int numVertices;
};

void loadGraphFromFile(char* filename, struct Graph* graph) {
    FILE* file = fopen(filename, "r");
    if (!file) { perror(filename); return; }

    char name[100];
    int a, b,maxNode = -1, edgeCount = 0;
    float w;
    while (fscanf(file, "%s %d %d %f", name, &a, &b, &w) == 4) {
        a--; b--;
        if (a > maxNode) maxNode = a;
        if (b > maxNode) maxNode = b;
        edgeCount++;
    }

    graph->numVertices = maxNode + 1;
    graph->vertices = calloc(graph->numVertices, sizeof(struct Vertex));
    for (int i = 0; i < graph->numVertices; i++) {          // ← klamry
        graph->vertices[i].name = i < 10 ? '0' + i : 'A' + i - 10;
        graph->vertices[i].edges = malloc(edgeCount * sizeof(struct Edge));
    }

    rewind(file);
    while (fscanf(file, "%s %d %d %f", name, &a, &b, &w) == 4) {
        a--; b--;
        struct Vertex* v = &graph->vertices[a];
        v->edges[v->numEdges++] = (struct Edge){ strdup(name), w, a, b };
    }

    fclose(file);
}

void freeGraph(struct Graph* graph) {
    for (int i = 0; i < graph->numVertices; i++) {
        for (int j = 0; j < graph->vertices[i].numEdges; j++)
            free(graph->vertices[i].edges[j].name);
        free(graph->vertices[i].edges);
    }
    free(graph->vertices);
}

int main() {
    struct Graph graph = {NULL, 0};
    loadGraphFromFile("input.txt", &graph);
    fprintf(stdout, "Vertex %c has %d edges\n", graph.vertices[0].name, graph.vertices[0].numEdges);  // ← stdout
    freeGraph(&graph);
    return 0;
}