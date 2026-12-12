#include "graph_ops.h"

static void DFS(const MGraph *g, int v, bool seen[], int order[], int *n)
{
    seen[v] = true;
    order[(*n)++] = v;
    for (int w = FirstNeighbor(g, v); w >= 0; w = NextNeighbor(g, v, w))
        if (!seen[w])
            DFS(g, w, seen, order, n);
}

int DFSTraverse(const MGraph *g, int order[])
{
    bool seen[MaxVertexNum] = {false};
    int n = 0, components = 0;
    for (int s = 0; s < g->vexNum; ++s) {
        if (!seen[s]) {
            ++components;
            DFS(g, s, seen, order, &n);
        }
    }
    return components;
}
