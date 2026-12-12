#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Order 5. Slot 5 holds a temporary overflow. Page 0 means no child.
enum { MAX = 4, MIN = 2, CAP = 256 };
typedef struct {
    int n, key[MAX + 1], child[MAX + 2];
} Page;
static Page page[CAP];
static int used, root;

// Monotonic arena for this bounded demonstration, reset between runs.
static int NewPage(void)
{
    if (used + 1 >= CAP)
        abort();
    page[++used] = (Page){0};
    return used;
}

static int LowerBound(int p, int k)
{
    int i = 0;
    while (i < page[p].n && page[p].key[i] < k)
        ++i;
    return i;
}

static bool Find(int p, int k)
{
    while (p) {
        int i = LowerBound(p, k);
        if (i < page[p].n && page[p].key[i] == k)
            return true;
        p = page[p].child[i];
    }
    return false;
}

// Insert key k and its right child. The left child stays at index i.
static void Put(int p, int i, int k, int right)
{
    for (int j = page[p].n; j > i; --j) {
        page[p].key[j] = page[p].key[j - 1];
        page[p].child[j + 1] = page[p].child[j];
    }
    page[p].key[i] = k;
    page[p].child[i + 1] = right;
    ++page[p].n;
}

// Remove key i and its right child.
static void Drop(int p, int i)
{
    --page[p].n;
    for (int j = i; j < page[p].n; ++j) {
        page[p].key[j] = page[p].key[j + 1];
        page[p].child[j + 1] = page[p].child[j + 2];
    }
}

static void Split(int parent, int i)
{
    int a = page[parent].child[i];
    int b = NewPage();
    page[b].child[0] = page[a].child[3];
    for (int j = 3; j < 5; ++j)
        Put(b, page[b].n, page[a].key[j], page[a].child[j + 1]);
    Put(parent, i, page[a].key[2], b);
    page[a].n = MIN;
}

static void Add(int p, int k)
{
    int i = LowerBound(p, k);
    int c = page[p].child[i];
    if (!c) {
        Put(p, i, k, 0);
        return;
    }
    Add(c, k);
    if (page[c].n > MAX)
        Split(p, i);
}

static bool Insert(int k)
{
    if (Find(root, k))
        return false;
    if (!root)
        root = NewPage();
    Add(root, k);
    if (page[root].n > MAX) {
        int top = NewPage();
        page[top].child[0] = root;
        Split(top, 0);
        root = top;
    }
    return true;
}

static void Repair(int p, int i)
{
    int x = page[p].child[i];
    int l = i > 0 ? page[p].child[i - 1] : 0;
    int r = i < page[p].n ? page[p].child[i + 1] : 0;
    if (l && page[l].n > MIN) {
        int n = page[l].n;
        Put(x, 0, page[p].key[i - 1], page[x].child[0]);
        page[x].child[0] = page[l].child[n];
        page[p].key[i - 1] = page[l].key[n - 1];
        Drop(l, n - 1);
    } else if (r && page[r].n > MIN) {
        Put(x, page[x].n, page[p].key[i], page[r].child[0]);
        page[p].key[i] = page[r].key[0];
        page[r].child[0] = page[r].child[1];
        Drop(r, 0);
    } else {
        int j = l ? i - 1 : i;
        int a = page[p].child[j];
        int b = page[p].child[j + 1];
        Put(a, page[a].n, page[p].key[j], page[b].child[0]);
        for (int t = 0; t < page[b].n; ++t)
            Put(a, page[a].n, page[b].key[t], page[b].child[t + 1]);
        Drop(p, j);
    }
}

// The key is known to exist. Use the successor for an internal hit.
static void Erase(int p, int k)
{
    int i = LowerBound(p, k);
    if (!page[p].child[0]) {
        Drop(p, i);
        return;
    }
    if (i < page[p].n && page[p].key[i] == k) {
        int q = page[p].child[i + 1];
        while (page[q].child[0])
            q = page[q].child[0];
        k = page[q].key[0];
        page[p].key[i] = k;
        ++i;
    }
    int c = page[p].child[i];
    Erase(c, k);
    if (page[c].n < MIN)
        Repair(p, i);
}

static bool Delete(int k)
{
    if (!Find(root, k))
        return false;
    Erase(root, k);
    if (!page[root].n)
        root = page[root].child[0];
    return true;
}

// B+ tree from the article. Each branch entry stores a subtree maximum.
typedef struct {
    int n, key[4], child[4], next;
} IndexPage;
static const IndexPage idx[] = {
    {0},
    {2, {15,56}, {2,3}, 0},
    {3, {3,9,15}, {4,5,6}, 0},
    {3, {35,42,56}, {7,8,9}, 0},
    {2, {1,3}, {0}, 5},
    {3, {6,8,9}, {0}, 6},
    {2, {13,15}, {0}, 7},
    {2, {30,35}, {0}, 8},
    {2, {40,42}, {0}, 9},
    {4, {47,48,50,56}, {0}, 0}
};

static int Range(int lo, int hi, int out[16])
{
    int p = 1, count = 0;
    while (idx[p].child[0]) {
        int i = 0;
        while (i < idx[p].n && idx[p].key[i] < lo)
            ++i;
        if (i == idx[p].n)
            return 0;
        p = idx[p].child[i];
    }
    for (; p; p = idx[p].next) {
        for (int i = 0; i < idx[p].n; ++i) {
            int k = idx[p].key[i];
            if (k > hi)
                return count;
            if (k >= lo)
                out[count++] = k;
            if (k == hi)
                return count;
        }
    }
    return count;
}

static void Show(int p)
{
    printf("[");
    for (int i = 0; i < page[p].n; ++i)
        printf("%s%d", i ? " " : "", page[p].key[i]);
    printf("]");
    for (int i = 0; i <= page[p].n; ++i)
        if (page[p].child[i]) {
            printf(" ");
            Show(page[p].child[i]);
        }
}

int main(void)
{
    int keys[] = {25, 38, 49, 60, 80, 90};
    for (int i = 0; i < 6; ++i)
        Insert(keys[i]);
    Show(root);
    putchar('\n');
    Delete(25);
    Show(root);
    putchar('\n');
    Delete(38);
    Show(root);
    putchar('\n');
    int out[16];
    int n = Range(8, 35, out);
    printf("B+ [8,35]:");
    for (int i = 0; i < n; ++i)
        printf(" %d", out[i]);
    putchar('\n');
    return 0;
}
