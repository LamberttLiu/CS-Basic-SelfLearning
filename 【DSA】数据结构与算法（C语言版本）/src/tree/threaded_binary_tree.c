#include <stdbool.h>
#include <stdio.h>

typedef struct Node {
    char data;
    struct Node *left;
    struct Node *right;
    struct Node *parent;
    bool lthread;
    bool rthread;
} Node;

typedef enum { PREORDER, INORDER, POSTORDER } Order;

static Node *LeftChild(Node *node)
{
    return node->lthread ? NULL : node->left;
}

static Node *RightChild(Node *node)
{
    return node->rthread ? NULL : node->right;
}

static void ClearThreads(Node *node)
{
    if (node == NULL) {
        return;
    }
    node->left = LeftChild(node);
    node->right = RightChild(node);
    node->lthread = false;
    node->rthread = false;
    ClearThreads(node->left);
    ClearThreads(node->right);
}

static void Visit(Node *node, Node **prev)
{
    if (node->left == NULL) {
        node->left = *prev;
        node->lthread = true;
    }
    if (*prev != NULL && (*prev)->right == NULL) {
        (*prev)->right = node;
        (*prev)->rthread = true;
    }
    *prev = node;
}

static void ThreadWalk(Node *node, Node *parent, Order order, Node **prev)
{
    if (node == NULL) {
        return;
    }

    Node *left = node->left;
    Node *right = node->right;
    node->parent = parent;

    if (order == PREORDER) {
        Visit(node, prev);
    }
    ThreadWalk(left, node, order, prev);
    if (order == INORDER) {
        Visit(node, prev);
    }
    ThreadWalk(right, node, order, prev);
    if (order == POSTORDER) {
        Visit(node, prev);
    }
}

static void ThreadTree(Node *root, Order order)
{
    ClearThreads(root);
    Node *prev = NULL;
    ThreadWalk(root, NULL, order, &prev);
    if (prev != NULL && prev->right == NULL) {
        prev->rthread = true;
    }
}

static Node *InorderFirst(Node *node)
{
    while (node != NULL && LeftChild(node) != NULL) {
        node = LeftChild(node);
    }
    return node;
}

static Node *InorderNext(Node *node)
{
    return node->rthread ? node->right : InorderFirst(node->right);
}

static Node *InorderPrev(Node *node)
{
    if (node->lthread) {
        return node->left;
    }
    node = node->left;
    while (RightChild(node) != NULL) {
        node = RightChild(node);
    }
    return node;
}

static Node *PreorderNext(Node *node)
{
    Node *left = LeftChild(node);
    return left != NULL ? left : node->right;
}

static Node *PreorderPrev(Node *node)
{
    if (node->lthread) {
        return node->left;
    }
    Node *parent = node->parent;
    if (parent == NULL || node == LeftChild(parent)) {
        return parent;
    }

    Node *last = LeftChild(parent);
    if (last == NULL) {
        return parent;
    }
    while (LeftChild(last) != NULL || RightChild(last) != NULL) {
        Node *right = RightChild(last);
        last = right != NULL ? right : LeftChild(last);
    }
    return last;
}

static Node *PostorderFirst(Node *node)
{
    while (node != NULL) {
        Node *left = LeftChild(node);
        Node *right = RightChild(node);
        if (left == NULL && right == NULL) {
            break;
        }
        node = left != NULL ? left : right;
    }
    return node;
}

static Node *PostorderNext(Node *node)
{
    if (node->rthread) {
        return node->right;
    }
    Node *parent = node->parent;
    if (parent != NULL && node == LeftChild(parent) && RightChild(parent) != NULL) {
        return PostorderFirst(RightChild(parent));
    }
    return parent;
}

static Node *PostorderPrev(Node *node)
{
    if (node->lthread) {
        return node->left;
    }
    Node *right = RightChild(node);
    return right != NULL ? right : LeftChild(node);
}

static void PrintOrder(const char *name, Node *first,
                       Node *(*next)(Node *), Node *(*prev)(Node *))
{
    printf("%s:", name);
    Node *last = NULL;
    for (Node *node = first; node != NULL; node = next(node)) {
        printf(" %c", node->data);
        last = node;
    }
    printf(" | reverse:");
    for (Node *node = last; node != NULL; node = prev(node)) {
        printf(" %c", node->data);
    }
    putchar('\n');
}

int main(void)
{
    Node d = {.data = 'D'};
    Node e = {.data = 'E'};
    Node b = {.data = 'B', .right = &d};
    Node c = {.data = 'C', .left = &e};
    Node a = {.data = 'A', .left = &b, .right = &c};

    ThreadTree(&a, PREORDER);
    PrintOrder("Preorder ", &a, PreorderNext, PreorderPrev);
    ThreadTree(&a, INORDER);
    PrintOrder("Inorder  ", InorderFirst(&a), InorderNext, InorderPrev);
    ThreadTree(&a, POSTORDER);
    PrintOrder("Postorder", PostorderFirst(&a), PostorderNext, PostorderPrev);
    return 0;
}
