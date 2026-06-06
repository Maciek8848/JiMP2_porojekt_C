#include "algorytmy.h"

void print_help() {
    printf("Uzycie:\n");
    printf("  ./graph -i <plik_wejsciowy> -o <plik_wyjsciowy> -a <algorytm> [opcje]\n\n");
    printf("Wymagane argumenty:\n");
    printf("  -i <plik>        Plik wejsciowy z grafem\n");
    printf("  -o <plik>        Plik wyjsciowy\n");
    printf("  -a <algorytm>    Algorytm: 'fr' - Fruchterman-Reingold lub 'tu' - Tutte Embedding\n\n");
    printf("Opcje:\n");
    printf("  -f <format>      Format wyjscia: 'text' (domyslnie) lub 'binary'\n");
    printf("  -iter <liczba>   Liczba iteracji\n");
    printf("  -k <stala>       Stala k (tylko FR)\n");
    printf("  -h               Wyswietl pomoc\n\n");

}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_help();
        return 1;
    }

    const char *input_file = NULL;
    const char *output_file = NULL;
    const char *algorithm = NULL;
    const char *format = "text";
    
    int iterations = -1; 
    double k = 2.0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0) {
            print_help();
            return 0;
        } else if (strcmp(argv[i], "-i") == 0 && i + 1 < argc) {
            input_file = argv[++i];
        } else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            output_file = argv[++i];
        } else if (strcmp(argv[i], "-a") == 0 && i + 1 < argc) {
            algorithm = argv[++i];
        } else if (strcmp(argv[i], "-f") == 0 && i + 1 < argc) {
            format = argv[++i];
        } else if (strcmp(argv[i], "-iter") == 0 && i + 1 < argc) {
            iterations = atoi(argv[++i]);
        } else if (strcmp(argv[i], "-k") == 0 && i + 1 < argc) {
            k = atof(argv[++i]);
        }
    }

    if (!input_file || !output_file || !algorithm) {
        printf("Blad: brakuje wymaganych argumentow.\n");
        print_help();
        return 1;
    }

    printf("Czytam graf z: %s\n", input_file);
    Graph *g = read_graph(input_file);
    if (g == NULL) {
        printf("Blad: nie udalo sie wczytac grafu.\n");
        return 1;
    }

    printf("Wczytano graf: %d wierzcholkow i %d krawedzi.\n", g->num_vertices, g->num_edges);
    printf("Wykonuje algorytm: %s\n", algorithm);

    if (strcmp(algorithm, "fr") == 0) {
        if (iterations == -1) iterations = 300;
        printf("Parametry (FR): iteracje=%d, k=%.2f\n", iterations, k);
        fruchterman_reingold(g, iterations, k);
    } else if (strcmp(algorithm, "tu") == 0 || strcmp(algorithm, "tutte") == 0) {
        if (iterations == -1) iterations = 100;
        printf("Parametry (Tutte): iteracje=%d\n", iterations);
        tutte_embedding(g, iterations);
    } else {
        printf("Bledny algorytm '%s'\n", algorithm);
        printf("Dostepne sa: 'fr' - Fruchterman-Reingold, 'tu' - Tutte Embedding\n");
        free_graph(g);
        return 1;
    }

    printf("Format wyjscia: %s\n", format);
    if (strcmp(format, "binary") == 0) {
        write_output_binary(g, output_file);
    } else {
        write_output_text(g, output_file);
    }

    free_graph(g);
    printf("Gotowe!\n");

    return 0;
}