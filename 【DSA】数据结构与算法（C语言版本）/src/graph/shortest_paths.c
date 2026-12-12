#include "adjacency_matrix.h"
#include <stdbool.h>

#define INF LLONG_MAX
typedef long long Dist;
_Static_assert(INT_MAX <= 2147483647, "Use at most 32-bit int weights");

static void Reset(const MGraph *g, int s, Dist d[], int prev[])
{
    for (int i = 0; i < g->vexNum; ++i) {
        d[i] = INF;
        prev[i] = -1;
    }
    d[s] = 0;
}

static void BFS(const MGraph *g, int s, Dist d[], int prev[])
{
    Reset(g, s, d, prev);
    int q[MaxVertexNum], head = 0, tail = 0;
    q[tail++] = s;
    while (head < tail) {
        int u = q[head++];
        for (int v = 0; v < g->vexNum; ++v) {
            if (g->edge[u][v] != INFINITY && d[v] == INF) {
                d[v] = d[u] + 1;
                prev[v] = u;
                q[tail++] = v;
            }
        }
    }
}

static bool Dijkstra(const MGraph *g, int s, Dist d[], int prev[])
{
    for (int i = 0; i < g->vexNum; ++i)
        for (int j = 0; j < g->vexNum; ++j)
            if (g->edge[i][j] < 0)
                return false;
    Reset(g, s, d, prev);
    bool done[MaxVertexNum] = {false};
    for (;;) {
        int u = -1;
        for (int v = 0; v < g->vexNum; ++v)
            if (!done[v] && d[v] != INF && (u < 0 || d[v] < d[u]))
                u = v;
        if (u < 0)
            return true;
        done[u] = true;
        for (int v = 0; v < g->vexNum; ++v) {
            int w = g->edge[u][v];
            if (!done[v] && w != INFINITY && d[u] + w < d[v]) {
                d[v] = d[u] + w;
                prev[v] = u;
            }
        }
    }
}

static bool Floyd(const MGraph *g, Dist d[][MaxVertexNum])
{
    int n = g->vexNum;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int w = g->edge[i][j];
            d[i][j] = w == INFINITY ? INF : w;
        }
        if (d[i][i] < 0)
            return false;
        d[i][i] = 0;
    }
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            if (d[i][k] == INF)
                continue;
            for (int j = 0; j < n; ++j) {
                if (d[k][j] == INF)
                    continue;
                Dist via = d[i][k] + d[k][j];
                if (via < d[i][j])
                    d[i][j] = via;
                if (i == j && d[i][j] < 0)
                    return false;
            }
        }
    }
    return true;
}

static void Path(const MGraph *g, int v, const Dist d[], const int prev[])
{
    if (d[v] == INF) {
        puts("unreachable");
        return;
    }
    int stack[MaxVertexNum], n = 0;
    for (int u = v; u >= 0; u = prev[u])
        stack[n++] = u;
    while (n > 0) {
        printf("%c", g->vex[stack[--n]]);
        if (n > 0)
            printf(" -> ");
    }
    printf(" (%lld)\n", d[v]);
}

int main(void)
{
    MGraph g = {.vex = "ABCDE", .vexNum = 5, .arcNum = 6};
    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 5; ++j)
            g.edge[i][j] = INFINITY;
    g.edge[0][1] = g.edge[1][0] = 4;
    g.edge[0][2] = g.edge[2][0] = 1;
    g.edge[1][3] = g.edge[3][1] = 2;
    g.edge[2][3] = g.edge[3][2] = 3;
    g.edge[2][4] = g.edge[4][2] = 7;
    g.edge[3][4] = g.edge[4][3] = 6;

    Dist d[MaxVertexNum], all[MaxVertexNum][MaxVertexNum];
    int prev[MaxVertexNum];
    BFS(&g, 0, d, prev);
    printf("BFS hops: ");
    Path(&g, 3, d, prev);
    if (!Floyd(&g, all))
        return 1;
    for (int s = 0; s < 5; ++s) {
        if (!Dijkstra(&g, s, d, prev))
            return 1;
        if (s == 0) {
            printf("Dijkstra cost: ");
            Path(&g, 3, d, prev);
        }
        for (int v = 0; v < 5; ++v)
            if (d[v] != all[s][v])
                return 1;
    }
    puts("Floyd:");
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j)
            printf("%s%lld", j ? " " : "", all[i][j]);
        putchar('\n');
    }
    return 0;
}
