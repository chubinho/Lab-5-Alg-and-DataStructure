#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C"
{
#endif

    typedef struct
    {
        int u;
        int v;
        int weight;
    } Edge;

    typedef struct
    {
        int num_vertices;
        int num_edges;
        Edge *edges;
    } Graph;

    Graph *graph_create(int num_vertices);
    void graph_free(Graph *graph);
    int graph_add_edge(Graph *graph, int u, int v, int weight);
    Graph *graph_load_from_file(const char *filename);
    int graph_save_to_file(const Graph *graph, const char *filename);
    void graph_print(const Graph *graph);

    typedef struct
    {
        int *parent;
        int *rank;
        int size;
    } DSU;

    DSU *dsu_create(int size);
    void dsu_free(DSU *dsu);
    int dsu_find(DSU *dsu, int x);
    void dsu_union(DSU *dsu, int x, int y);

    Edge *kruskal_mst(Graph *graph, int *mst_size);
    int save_mst_result(const Edge *mst, int mst_size, int total_weight, const char *filename);

#ifdef __cplusplus
}
#endif

#endif