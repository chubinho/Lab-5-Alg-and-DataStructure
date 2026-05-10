#include <stdio.h>
#include "graph.h"

Graph *graph_create(int num_vertices)
{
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
    if (!graph || u < 0 || v < 0 || u >= graph->num_vertices || v >= graph->num_vertices)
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
    if (fscanf(file, "%d %d", &num_vertices, &num_edges) != 2)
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