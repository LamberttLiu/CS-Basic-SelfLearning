#include "graph_ops.h"
#include <stdlib.h>

static void Init(MGraph *g, int n)
{
    g->vexNum = n;
    g->arcNum = 0;
    for (int u = 0; u < n; ++u) {
        g->vex[u] = (char)('A' + u);
        for (int v = 0; v < n; ++v)
            g->edge[u][v] = INFINITY;
    }
}

static bool Valid(const MGraph *g, int v)
{
    return v >= 0 && v < g->vexNum;
}

static bool Adjacent(const MGraph *g, int u, int v)
{
    return Valid(g, u) && Valid(g, v) && g->edge[u][v] != INFINITY;
}

static bool AddEdge(MGraph *g, int u, int v, int weight)
{
    if (!Valid(g, u) || !Valid(g, v) || u == v || weight == INFINITY || Adjacent(g, u, v))
        return false;
    g->edge[u][v] = g->edge[v][u] = weight;
    ++g->arcNum;
    return true;
}

static bool RemoveEdge(MGraph *g, int u, int v)
{
    if (!Adjacent(g, u, v))
        return false;
    g->edge[u][v] = g->edge[v][u] = INFINITY;
    --g->arcNum;
    return true;
}

int NextNeighbor(const MGraph *g, int v, int after)
{
    if (!Valid(g, v) || after < -1 || after >= g->vexNum)
        return -1;
    for (int w = after + 1; w < g->vexNum; ++w)
        if (Adjacent(g, v, w))
            return w;
    return -1;
}

int FirstNeighbor(const MGraph *g, int v)
{
    return NextNeighbor(g, v, -1);
}

static void Take(Forest *f, int u, int v, int weight)
{
    f->edges[f->count++] = (Edge){u, v, weight};
    f->weight += weight;
    --f->components;
}

Forest Prim(const MGraph *g)
{
    Forest f = {.components = g->vexNum};
    bool used[MaxVertexNum] = {false};
    int cost[MaxVertexNum], from[MaxVertexNum];
    for (int i = 0; i < g->vexNum; ++i) {
        cost[i] = INFINITY;
        from[i] = -1;
    }
    for (int s = 0; s < g->vexNum; ++s) {
        if (used[s])
            continue;
        cost[s] = 0;
        for (;;) {
            int u = -1;
            for (int v = 0; v < g->vexNum; ++v)
                if (!used[v] && cost[v] != INFINITY && (u < 0 || cost[v] < cost[u]))
                    u = v;
            if (u < 0)
                break;
            used[u] = true;
            if (from[u] >= 0)
                Take(&f, from[u], u, cost[u]);
            for (int v = 0; v < g->vexNum; ++v) {
                if (!used[v] && g->edge[u][v] < cost[v]) {
                    cost[v] = g->edge[u][v];
                    from[v] = u;
                }
            }
        }
    }
    return f;
}

static int Compare(const void *a, const void *b)
{
    const Edge *x = a, *y = b;
    return (x->weight > y->weight) - (x->weight < y->weight);
}

static int Find(int parent[], int v)
{
    if (parent[v] < 0)
        return v;
    parent[v] = Find(parent, parent[v]);
    return parent[v];
}

Forest Kruskal(const MGraph *g)
{
    Forest f = {.components = g->vexNum};
    Edge edges[MaxVertexNum * (MaxVertexNum - 1) / 2];
    int parent[MaxVertexNum], m = 0;
    for (int u = 0; u < g->vexNum; ++u) {
        parent[u] = -1;
        for (int v = u + 1; v < g->vexNum; ++v)
            if (Adjacent(g, u, v))
                edges[m++] = (Edge){u, v, g->edge[u][v]};
    }
    qsort(edges, m, sizeof edges[0], Compare);
    for (int i = 0; i < m && f.components > 1; ++i) {
        Edge e = edges[i];
        int a = Find(parent, e.u), b = Find(parent, e.v);
        if (a == b)
            continue;
        if (parent[a] > parent[b]) {
            int tmp = a;
            a = b;
            b = tmp;
        }
        parent[a] += parent[b];
        parent[b] = a;
        Take(&f, e.u, e.v, e.weight);
    }
    return f;
}

static void Show(const MGraph *g, const char *name, Forest f)
{
    printf("%s:", name);
    for (int i = 0; i < f.count; ++i) {
        Edge e = f.edges[i];
        printf(" %c%c(%d)", g->vex[e.u], g->vex[e.v], e.weight);
    }
    printf(" total=%lld components=%d\n", f.weight, f.components);
}

int main(void)
{
    MGraph g;
    Init(&g, 5);
    AddEdge(&g, 0, 1, 4);
    AddEdge(&g, 0, 2, 1);
    AddEdge(&g, 1, 3, 2);
    AddEdge(&g, 2, 3, 3);
    AddEdge(&g, 2, 4, 7);
    AddEdge(&g, 3, 4, 6);
    int bfs[MaxVertexNum], dfs[MaxVertexNum];
    BFSTraverse(&g, bfs);
    DFSTraverse(&g, dfs);
    printf("BFS:");
    for (int i = 0; i < g.vexNum; ++i)
        printf(" %c", g.vex[bfs[i]]);
    printf("\nDFS:");
    for (int i = 0; i < g.vexNum; ++i)
        printf(" %c", g.vex[dfs[i]]);
    putchar('\n');
    Show(&g, "Prim", Prim(&g));
    Show(&g, "Kruskal", Kruskal(&g));
    RemoveEdge(&g, 2, 4);
    RemoveEdge(&g, 3, 4);
    Show(&g, "Prim", Prim(&g));
    Show(&g, "Kruskal", Kruskal(&g));
    return 0;
}
