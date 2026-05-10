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