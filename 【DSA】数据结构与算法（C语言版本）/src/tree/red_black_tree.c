#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

enum { LEFT, RIGHT };
enum { BLACK, RED };
typedef struct Node Node;
struct Node {
    int key, color;
    Node *parent, *child[2];
};

// Single tree. All missing children share this black sentinel.
static Node nil = {0, BLACK, &nil, {&nil, &nil}};
#define NIL (&nil)
static Node *root = NIL;

static Node *Find(int key)
{
    Node *x = root;
    while (x != NIL && key != x->key)
        x = x->child[key > x->key];
    return x;
}

static int Side(Node *x)
{
    return x == x->parent->child[RIGHT];
}

static void Replace(Node *old, Node *next)
{
    if (old == root)
        root = next;
    else
        old->parent->child[Side(old)] = next;
    if (next != NIL)
        next->parent = old->parent;
}

// Promote x's child on side d. RIGHT means a left rotation.
static void Promote(Node *x, int d)
{
    Node *y = x->child[d];
    Node *middle = y->child[1 - d];
    x->child[d] = middle;
    if (middle != NIL)
        middle->parent = x;
    Replace(x, y);
    y->child[1 - d] = x;
    x->parent = y;
}

static void FixInsert(Node *n)
{
    while (n->parent->color == RED) {
        Node *p = n->parent;
        Node *g = p->parent;
        int d = Side(p);
        Node *u = g->child[1 - d];
        if (u->color == RED) {
            p->color = u->color = BLACK;
            g->color = RED;
            n = g;
            continue;
        }
        if (Side(n) != d) {
            Promote(p, 1 - d);
            p = n;
        }
        p->color = BLACK;
        g->color = RED;
        Promote(g, d);
        break;
    }
    root->color = BLACK;
}

// 1 inserted, 0 duplicate, -1 allocation failure.
static int Insert(int key)
{
    Node *p = NIL;
    Node *x = root;
    while (x != NIL) {
        if (key == x->key)
            return 0;
        p = x;
        x = x->child[key > x->key];
    }
    Node *n = malloc(sizeof *n);
    if (!n)
        return -1;
    *n = (Node){key, RED, p, {NIL, NIL}};
    if (p == NIL)
        root = n;
    else
        p->child[key > p->key] = n;
    FixInsert(n);
    return 1;
}

// Keep p explicitly because NIL has no unique parent.
static void FixDelete(Node *x, Node *p)
{
    while (x != root && x->color == BLACK) {
        int d = (x == p->child[RIGHT]);
        Node *s = p->child[1 - d];
        if (s->color == RED) {                  // 1: red sibling
            s->color = BLACK;
            p->color = RED;
            Promote(p, 1 - d);
            s = p->child[1 - d];
        }
        if (s->child[d]->color == BLACK &&
            s->child[1 - d]->color == BLACK) {  // 2: both black
            s->color = RED;
            x = p;
            p = x->parent;
            continue;
        }
        if (s->child[1 - d]->color == BLACK) {  // 3: only near red
            s->child[d]->color = BLACK;
            s->color = RED;
            Promote(s, d);
            s = p->child[1 - d];
        }
        s->color = p->color;                    // 4: far red
        p->color = BLACK;
        s->child[1 - d]->color = BLACK;
        Promote(p, 1 - d);
        break;
    }
    x->color = BLACK;
}

static bool Delete(int key)
{
    Node *y = Find(key);
    if (y == NIL)
        return false;
    if (y->child[LEFT] != NIL && y->child[RIGHT] != NIL) {
        Node *z = y;
        y = z->child[RIGHT];
        while (y->child[LEFT] != NIL)
            y = y->child[LEFT];
        z->key = y->key;
    }
    Node *x = y->child[y->child[LEFT] == NIL];
    Node *p = y->parent;
    int color = y->color;
    Replace(y, x);
    free(y);
    if (color == BLACK)
        FixDelete(x, p);
    return true;
}

#ifdef RB_TEST
#include <assert.h>

static int Check(Node *x, Node *parent, int low, int high, unsigned *seen)
{
    if (x == NIL)
        return 1;
    assert(x->parent == parent && low < x->key && x->key < high);
    assert(x->color == BLACK || x->color == RED);
    assert(parent->color == BLACK || x->color == BLACK);
    *seen |= 1u << x->key;
    int left = Check(x->child[LEFT], x, low, x->key, seen);
    int right = Check(x->child[RIGHT], x, x->key, high, seen);
    assert(left == right);
    return left + (x->color == BLACK);
}

static void Verify(unsigned expected)
{
    unsigned seen = 0;
    assert(root->color == BLACK && NIL->color == BLACK);
    Check(root, NIL, -1, 6, &seen);
    assert(seen == expected);
}

static unsigned long cases;

static void Permute(int order[12], int pos, unsigned available)
{
    if (pos == 12) {
        unsigned mask = 0;
        for (int i = 0; i < 6; ++i) {
            assert(Insert(order[i]) == 1);
            mask |= 1u << order[i];
            Verify(mask);
        }
        assert(Insert(order[0]) == 0 && !Delete(-1));
        Verify(mask);
        for (int i = 6; i < 12; ++i) {
            assert(Delete(order[i]));
            mask &= ~(1u << order[i]);
            Verify(mask);
        }
        ++cases;
        return;
    }
    if (pos == 6)
        available = 63u;
    for (int k = 0; k < 6; ++k) {
        unsigned bit = 1u << k;
        if (available & bit) {
            order[pos] = k;
            Permute(order, pos + 1, available ^ bit);
        }
    }
}

int main(void)
{
    int order[12];
    Permute(order, 0, 63u);
    printf("%lu cases passed\n", cases);
    return 0;
}
#else
static void Print(Node *x)
{
    if (x == NIL)
        return;
    Print(x->child[LEFT]);
    printf(" %d%c", x->key, x->color == BLACK ? 'B' : 'R');
    Print(x->child[RIGHT]);
}

int main(void)
{
    int keys[] = {10, 5, 20, 15};
    for (size_t i = 0; i < sizeof keys / sizeof keys[0]; ++i) {
        if (Insert(keys[i]) != 1) {
            while (root != NIL)
                Delete(root->key);
            return EXIT_FAILURE;
        }
    }
    printf("before, root=%d:", root->key);
    Print(root);
    Delete(5);
    printf("\nafter,  root=%d:", root->key);
    Print(root);
    putchar('\n');
    while (root != NIL)
        Delete(root->key);
    return 0;
}
#endif
