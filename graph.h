#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

#endif
