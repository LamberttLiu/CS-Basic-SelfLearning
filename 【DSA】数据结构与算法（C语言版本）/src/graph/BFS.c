#include "graph_ops.h"

int BFSTraverse(const MGraph *g, int order[])
{
    bool seen[MaxVertexNum] = {false};
    int queue[MaxVertexNum];
    int head = 0, tail = 0, components = 0;
    for (int s = 0; s < g->vexNum; ++s) {
        if (seen[s])
            continue;
        ++components;
        seen[s] = true;
        queue[tail++] = s;
        while (head < tail) {
            int v = queue[head];
            order[head++] = v;
            for (int w = FirstNeighbor(g, v); w >= 0; w = NextNeighbor(g, v, w)) {
                if (!seen[w]) {
                    seen[w] = true;
                    queue[tail++] = w;
                }
            }
        }
    }
    return components;
}
