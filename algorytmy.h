#ifndef ALGORYTMY_H
#define ALGORYTMY_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Definicja liczby PI na wypadek, gdyby kompilator jej nie posiadał
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define MAX_VERTICES 1000
#define MAX_EDGES 5000

typedef struct {
    int id;
    double x;
    double y;
    double fx;  
    double fy;  
} Vertex;

typedef struct {
    char name[256];
    int from;
    int to;
    double weight;
} Edge;

typedef struct {
    Vertex vertices[MAX_VERTICES];
    Edge edges[MAX_EDGES];
    int num_vertices;
    int num_edges;
} Graph;


Graph* read_graph(const char *filename);
void free_graph(Graph *g);

void fruchterman_reingold(Graph *g, int iterations, double k);
void tutte_embedding(Graph *g, int iterations);

void write_output_text(Graph *g, const char *filename);
void write_output_binary(Graph *g, const char *filename);

#endif