#include "algorytmy.h"

Graph* read_graph(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("nie mozna otworzyc %s\n", filename);
        return NULL;
    }

    Graph *g = (Graph*)malloc(sizeof(Graph));
    g->num_vertices = 0;
    g->num_edges = 0;

    int vertex_map[MAX_VERTICES];
    for (int i = 0; i < MAX_VERTICES; i++) 
    {
        vertex_map[i] = -1;
    }
    char line[512];
    while (fgets(line, sizeof(line), f)) {
        char edge_name[256];
        int from, to;
        double weight;

        int result = sscanf(line, "%s %d %d %lf", edge_name, &from, &to, &weight);
        if (result < 4) {
            printf("Nieprawidlowy format linii: %s\n", line);
            continue;
        }
        if (vertex_map[from] == -1) {
            vertex_map[from] = g->num_vertices;
            g->vertices[g->num_vertices].id = from;
            g->vertices[g->num_vertices].x = 0.0;
            g->vertices[g->num_vertices].y = 0.0;
            g->num_vertices++;
        }

        if (vertex_map[to] == -1) {
            vertex_map[to] = g->num_vertices;
            g->vertices[g->num_vertices].id = to;
            g->vertices[g->num_vertices].x = 0.0;
            g->vertices[g->num_vertices].y = 0.0;
            g->num_vertices++;
        }

        if (g->num_edges < MAX_EDGES) {
            strcpy(g->edges[g->num_edges].name, edge_name);
            g->edges[g->num_edges].from = vertex_map[from];
            g->edges[g->num_edges].to = vertex_map[to];
            g->edges[g->num_edges].weight = weight;
            g->num_edges++;
        }
    }

    fclose(f);
    return g;
}

void free_graph(Graph *g) {
    if (g){
        free(g);
    } 
}

void fruchterman_reingold(Graph *g, int iterations, double k) {
    if (g->num_vertices == 0) return;

    for (int i = 0; i < g->num_vertices; i++) {
        g->vertices[i].x = (double)rand() / RAND_MAX * 10.0;
        g->vertices[i].y = (double)rand() / RAND_MAX * 10.0;
    }

    double t = 1.0;

    for (int iter = 0; iter < iterations; iter++) {
        for (int i = 0; i < g->num_vertices; i++) {
            g->vertices[i].fx = 0.0;
            g->vertices[i].fy = 0.0;
        }

        for (int i = 0; i < g->num_vertices; i++) {
            for (int j = i + 1; j < g->num_vertices; j++) {
                double dx = g->vertices[j].x - g->vertices[i].x;
                double dy = g->vertices[j].y - g->vertices[i].y;
                double dist = sqrt((dx * dx) + (dy * dy));

                if (dist > 0.001) {
                    double force = -k * k / dist;
                    double fx = force * dx / dist;
                    double fy = force * dy / dist;

                    g->vertices[i].fx += fx;
                    g->vertices[i].fy += fy;
                    g->vertices[j].fx -= fx;
                    g->vertices[j].fy -= fy;
                }
            }
        }

        for (int i = 0; i < g->num_edges; i++) {
            int u = g->edges[i].from;
            int v = g->edges[i].to;

            double dx = g->vertices[v].x - g->vertices[u].x;
            double dy = g->vertices[v].y - g->vertices[u].y;
            double dist = sqrt(dx * dx + dy * dy);

            if (dist > 0.001) {
                double force = dist * dist / k;
                double fx = force * dx / dist;
                double fy = force * dy / dist;

                g->vertices[u].fx += fx;
                g->vertices[u].fy += fy;
                g->vertices[v].fx -= fx;
                g->vertices[v].fy -= fy;
            }
        }

        for (int i = 0; i < g->num_vertices; i++) {
            double dist = sqrt(g->vertices[i].fx * g->vertices[i].fx + 
                               g->vertices[i].fy * g->vertices[i].fy);

            if (dist > 0.001) {
            double step = dist;
            if (step > t) {
                step = t;
            } 
                g->vertices[i].x += (g->vertices[i].fx / dist) * step;
                g->vertices[i].y += (g->vertices[i].fy / dist) * step;
            }
        }

        t = t * 0.95;
    }

    double min_x = g->vertices[0].x, max_x = g->vertices[0].x;
    double min_y = g->vertices[0].y, max_y = g->vertices[0].y;

    for (int i = 1; i < g->num_vertices; i++) {
        if (g->vertices[i].x < min_x) min_x = g->vertices[i].x;
        if (g->vertices[i].x > max_x) max_x = g->vertices[i].x;
        if (g->vertices[i].y < min_y) min_y = g->vertices[i].y;
        if (g->vertices[i].y > max_y) max_y = g->vertices[i].y;
    }

    double range_x = (max_x - min_x > 0.01) ? max_x - min_x : 1.0;
    double range_y = (max_y - min_y > 0.01) ? max_y - min_y : 1.0;

    for (int i = 0; i < g->num_vertices; i++) {
        g->vertices[i].x = (g->vertices[i].x - min_x) / range_x;
        g->vertices[i].y = (g->vertices[i].y - min_y) / range_y;
    }
}


void tutte_embedding(Graph *g, int iterations) {
    if (g->num_vertices < 3) return;

    int num_boundary = 4; 
    if (g->num_vertices < num_boundary) {
        num_boundary = g->num_vertices;
    }

    int is_boundary[MAX_VERTICES] = {0};

    
    for (int i = 0; i < num_boundary; i++) {
        double angle = 2.0 * 3.14 * i / num_boundary;
        g->vertices[i].x = cos(angle);
        g->vertices[i].y = sin(angle);
        is_boundary[i] = 1;
    }

    for (int i = num_boundary; i < g->num_vertices; i++) {
        g->vertices[i].x = 0.0;
        g->vertices[i].y = 0.0;
        is_boundary[i] = 0;
    }


    int degree[MAX_VERTICES] = {0};

    for (int i = 0; i < g->num_edges; i++) {
        degree[g->edges[i].from]++;
        degree[g->edges[i].to]++;
    }


    for (int iter = 0; iter < iterations; iter++) {
        double next_x[MAX_VERTICES] = {0};
        double next_y[MAX_VERTICES] = {0};


        for (int i = 0; i < g->num_edges; i++) {
            int u = g->edges[i].from;
            int v = g->edges[i].to;

            next_x[u] += g->vertices[v].x;
            next_y[u] += g->vertices[v].y;

            next_x[v] += g->vertices[u].x;
            next_y[v] += g->vertices[u].y;
        }


        for (int i = num_boundary; i < g->num_vertices; i++) {
            if (degree[i] > 0) {
                g->vertices[i].x = next_x[i] / degree[i];
                g->vertices[i].y = next_y[i] / degree[i];
            }
        }
    }

    double min_x = g->vertices[0].x, max_x = g->vertices[0].x;
    double min_y = g->vertices[0].y, max_y = g->vertices[0].y;

    for (int i = 1; i < g->num_vertices; i++) {
        if (g->vertices[i].x < min_x) min_x = g->vertices[i].x;
        if (g->vertices[i].x > max_x) max_x = g->vertices[i].x;
        if (g->vertices[i].y < min_y) min_y = g->vertices[i].y;
        if (g->vertices[i].y > max_y) max_y = g->vertices[i].y;
    }

    double range_x = (max_x - min_x > 0.001) ? max_x - min_x : 1.0;
    double range_y = (max_y - min_y > 0.001) ? max_y - min_y : 1.0;

    for (int i = 0; i < g->num_vertices; i++) {
        g->vertices[i].x = (g->vertices[i].x - min_x) / range_x;
        g->vertices[i].y = (g->vertices[i].y - min_y) / range_y;
    }
}


void write_output_text(Graph *g, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        printf("Blad: nie mozna otworzyc pliku %s\n", filename);
        return;
    }

    for (int i = 0; i < g->num_vertices; i++) {
        fprintf(f, "%d %.6f %.6f\n", 
                g->vertices[i].id,
                g->vertices[i].x,
                g->vertices[i].y);
    }

    fprintf(f, "# edges %d\n", g->num_edges);
    for (int i = 0; i < g->num_edges; i++) {
        int from_id = g->vertices[g->edges[i].from].id;
        int to_id = g->vertices[g->edges[i].to].id;
        fprintf(f, "%s %d %d %.6f\n",
                g->edges[i].name,
                from_id,
                to_id,
                g->edges[i].weight);
    }

    fclose(f);
    printf("Wynik zapisany do: %s\n", filename);
}

void write_output_binary(Graph *g, const char *filename) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        printf("Blad: nie mozna otworzyc pliku %s\n", filename);
        return;
    }


    fwrite(&g->num_vertices, sizeof(int), 1, f);

    for (int i = 0; i < g->num_vertices; i++) {
        fwrite(&g->vertices[i].id, sizeof(int), 1, f);
        fwrite(&g->vertices[i].x, sizeof(double), 1, f);
        fwrite(&g->vertices[i].y, sizeof(double), 1, f);
    }

    fwrite(&g->num_edges, sizeof(int), 1, f);
    for (int i = 0; i < g->num_edges; i++) {
        fwrite(g->edges[i].name, sizeof(char), sizeof(g->edges[i].name), f);
        int from_id = g->vertices[g->edges[i].from].id;
        int to_id = g->vertices[g->edges[i].to].id;
        fwrite(&from_id, sizeof(int), 1, f);
        fwrite(&to_id, sizeof(int), 1, f);
        fwrite(&g->edges[i].weight, sizeof(double), 1, f);
    }

    fclose(f);
    printf("Wynik zapisany do: %s\n", filename);
}