#ifndef GRAPH_OPS_H
#define GRAPH_OPS_H

#include <stdbool.h>
#include "adjacency_matrix.h"

// Dense vertex IDs 0..vexNum-1. INFINITY is reserved for absent edges.
typedef struct { int u, v, weight; } Edge;
typedef struct {
    Edge edges[MaxVertexNum];
    int count, components;
    long long weight;
} Forest;

int NextNeighbor(const MGraph *g, int v, int after);
int FirstNeighbor(const MGraph *g, int v);
int BFSTraverse(const MGraph *g, int order[]);
int DFSTraverse(const MGraph *g, int order[]);
Forest Prim(const MGraph *g);
Forest Kruskal(const MGraph *g);

#endif
