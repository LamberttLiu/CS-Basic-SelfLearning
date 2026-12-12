#include "adjacency_matrix.h"
#include <stdbool.h>

typedef long long Time;
_Static_assert(INT_MAX <= 2147483647, "Use at most 32-bit int durations");

static int Topological(const MGraph *g, int order[])
{
    int n = g->vexNum;
    int degree[MaxVertexNum] = {0};
    for (int u = 0; u < n; ++u)
        for (int v = 0; v < n; ++v)
            if (g->edge[u][v] != INFINITY)
                ++degree[v];

    int head = 0, tail = 0;
    for (int v = 0; v < n; ++v)
        if (degree[v] == 0)
            order[tail++] = v;
    while (head < tail) {
        int u = order[head++];
        for (int v = 0; v < n; ++v)
            if (g->edge[u][v] != INFINITY && --degree[v] == 0)
                order[tail++] = v;
    }
    return tail;
}

// Use a common start time 0 and a common project deadline for all sinks.
static bool Schedule(const MGraph *g, int order[], Time ve[], Time vl[])
{
    int n = g->vexNum;
    if (Topological(g, order) != n)
        return false;
    for (int i = 0; i < n; ++i)
        ve[i] = 0;
    Time finish = 0;
    for (int i = 0; i < n; ++i) {
        int u = order[i];
        if (ve[u] > finish)
            finish = ve[u];
        for (int v = 0; v < n; ++v) {
            int w = g->edge[u][v];
            if (w < 0)
                return false;
            if (w != INFINITY && ve[u] + w > ve[v])
                ve[v] = ve[u] + w;
        }
    }
    for (int i = 0; i < n; ++i)
        vl[i] = finish;
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        for (int v = 0; v < n; ++v) {
            int w = g->edge[u][v];
            if (w != INFINITY && vl[v] - w < vl[u])
                vl[u] = vl[v] - w;
        }
    }
    return true;
}

int main(void)
{
    MGraph g = {.vex = "ABCDEF", .vexNum = 6, .arcNum = 7};
    for (int i = 0; i < 6; ++i)
        for (int j = 0; j < 6; ++j)
            g.edge[i][j] = INFINITY;
    g.edge[0][1] = 3;
    g.edge[0][2] = 2;
    g.edge[1][3] = 4;
    g.edge[2][3] = 2;
    g.edge[2][4] = 5;
    g.edge[3][5] = 3;
    g.edge[4][5] = 2;
    int order[MaxVertexNum];
    Time ve[MaxVertexNum], vl[MaxVertexNum];
    if (!Schedule(&g, order, ve, vl))
        return 1;
    printf("order:");
    for (int i = 0; i < 6; ++i)
        printf(" %c", g.vex[order[i]]);
    printf("\nve:");
    for (int i = 0; i < 6; ++i)
        printf(" %lld", ve[i]);
    printf("\nvl:");
    for (int i = 0; i < 6; ++i)
        printf(" %lld", vl[i]);
    printf("\nduration: %lld\ncritical:", ve[5]);
    for (int u = 0; u < 6; ++u)
        for (int v = 0; v < 6; ++v)
            if (g.edge[u][v] != INFINITY && ve[u] == vl[v] - g.edge[u][v])
                printf(" %c->%c", g.vex[u], g.vex[v]);
    g.edge[5][2] = 1;
    ++g.arcNum;
    int count = Topological(&g, order);
    printf("\nwith F->C: %d/6\n", count);
    return count == 2 ? 0 : 1;
}
