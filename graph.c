#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"

Graph *graph_create(int num_vertices)
{
    if (num_vertices < 0)
        return NULL;
    Graph *graph = malloc(sizeof(Graph));
    if (!graph)
        return NULL;

    graph->num_vertices = num_vertices;
    graph->num_edges = 0;
    graph->edges = NULL;

    return graph;
}

void graph_free(Graph *graph)
{
    if (graph)
    {
        free(graph->edges);
        free(graph);
    }
}

int graph_add_edge(Graph *graph, int u, int v, int weight)
{
    if (!graph || u < 0 || v < 0 || u >= graph->num_vertices || v >= graph->num_vertices || u == v)
    {
        return -1;
    }

    Edge *new_edges = realloc(graph->edges, (graph->num_edges + 1) * sizeof(Edge));
    if (!new_edges)
        return -1;

    graph->edges = new_edges;
    graph->edges[graph->num_edges].u = u;
    graph->edges[graph->num_edges].v = v;
    graph->edges[graph->num_edges].weight = weight;
    graph->num_edges++;

    return 0;
}

Graph *graph_load_from_file(const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (!file)
        return NULL;

    int num_vertices, num_edges;
    if (fscanf(file, "%d %d", &num_vertices, &num_edges) != 2 || num_vertices < 0 || num_edges < 0)
    {
        fclose(file);
        return NULL;
    }

    Graph *graph = graph_create(num_vertices);
    if (!graph)
    {
        fclose(file);
        return NULL;
    }

    for (int i = 0; i < num_edges; i++)
    {
        int u, v, weight;
        if (fscanf(file, "%d %d %d", &u, &v, &weight) != 3)
        {
            graph_free(graph);
            fclose(file);
            return NULL;
        }
        graph_add_edge(graph, u, v, weight);
    }

    fclose(file);
    return graph;
}

int graph_save_to_file(const Graph *graph, const char *filename)
{
    if (!graph || !filename)
        return -1;

    FILE *file = fopen(filename, "w");
    if (!file)
        return -1;

    fprintf(file, "%d %d\n", graph->num_vertices, graph->num_edges);
    for (int i = 0; i < graph->num_edges; i++)
    {
        fprintf(file, "%d %d %d\n", graph->edges[i].u, graph->edges[i].v, graph->edges[i].weight);
    }

    fclose(file);
    return 0;
}

void graph_print(const Graph *graph)
{
    if (!graph)
        return;

    printf("Vertices: %d, Edges: %d\n", graph->num_vertices, graph->num_edges);
    for (int i = 0; i < graph->num_edges; i++)
    {
        printf("Edge %d: %d - %d (weight: %d)\n", i, graph->edges[i].u, graph->edges[i].v, graph->edges[i].weight);
    }
}

DSU *dsu_create(int size)
{
    if (size <= 0)
        return NULL;
    DSU *dsu = malloc(sizeof(DSU));
    if (!dsu)
        return NULL;

    dsu->parent = malloc(size * sizeof(int));
    dsu->rank = malloc(size * sizeof(int));
    dsu->size = size;

    if (!dsu->parent || !dsu->rank)
    {
        free(dsu->parent);
        free(dsu->rank);
        free(dsu);
        return NULL;
    }

    for (int i = 0; i < size; i++)
    {
        dsu->parent[i] = i;
        dsu->rank[i] = 0;
    }

    return dsu;
}

void dsu_free(DSU *dsu)
{
    if (dsu)
    {
        free(dsu->parent);
        free(dsu->rank);
        free(dsu);
    }
}

int dsu_find(DSU *dsu, int x)
{
    if(!dsu || x < 0 || x >= dsu->size) return -1;
    if (dsu->parent[x] != x)
    {
        dsu->parent[x] = dsu_find(dsu, dsu->parent[x]);
    }
    return dsu->parent[x];
}

void dsu_union(DSU *dsu, int x, int y)
{
    if (!dsu || x < 0 || x >= dsu->size || y < 0 || y >= dsu->size)
        return;
    int root_x = dsu_find(dsu, x);
    int root_y = dsu_find(dsu, y);

    if (root_x == root_y)
        return;

    if (dsu->rank[root_x] < dsu->rank[root_y])
    {
        dsu->parent[root_x] = root_y;
    }
    else if (dsu->rank[root_x] > dsu->rank[root_y])
    {
        dsu->parent[root_y] = root_x;
    }
    else
    {
        dsu->parent[root_y] = root_x;
        dsu->rank[root_x]++;
    }
}

int edge_compare(const void *a, const void *b)
{
    Edge *edge_a = (Edge *)a;
    Edge *edge_b = (Edge *)b;
    return edge_a->weight - edge_b->weight;
}

Edge *kruskal_mst(Graph *graph, int *mst_size)
{
    if (!graph || !mst_size)
        return NULL;

    if (graph->num_vertices <= 1) 
    {
        *mst_size = 0;
        return NULL;
    }

    Edge *edges_copy = malloc(graph->num_edges * sizeof(Edge));
    if (!edges_copy)
        return NULL;

    memcpy(edges_copy, graph->edges, graph->num_edges * sizeof(Edge));
    qsort(edges_copy, graph->num_edges, sizeof(Edge), edge_compare);

    Edge *mst = malloc((graph->num_vertices - 1) * sizeof(Edge));
    if (!mst)
    {
        free(edges_copy);
        return NULL;
    }

    DSU *dsu = dsu_create(graph->num_vertices);
    if (!dsu)
    {
        free(edges_copy);
        free(mst);
        return NULL;
    }

    *mst_size = 0;

    for (int i = 0; i < graph->num_edges && *mst_size < graph->num_vertices - 1; i++)
    {
        int u = edges_copy[i].u;
        int v = edges_copy[i].v;

        if (dsu_find(dsu, u) != dsu_find(dsu, v))
        {
            mst[*mst_size] = edges_copy[i];
            (*mst_size)++;
            dsu_union(dsu, u, v);
        }
    }

    dsu_free(dsu);
    free(edges_copy);

    return mst;
}

int save_mst_result(const Edge *mst, int mst_size, int total_weight, const char *filename)
{
    if (!mst || !filename)
        return -1;

    FILE *file = fopen(filename, "w");
    if (!file)
        return -1;

    fprintf(file, "MST Edges: %d\n", mst_size);
    fprintf(file, "Total Weight: %d\n\n", total_weight);

    for (int i = 0; i < mst_size; i++)
    {
        fprintf(file, "%d - %d (weight: %d)\n", mst[i].u, mst[i].v, mst[i].weight);
    }

    fclose(file);
    return 0;
}