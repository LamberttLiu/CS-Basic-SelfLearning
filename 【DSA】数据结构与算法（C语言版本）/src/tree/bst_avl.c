#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    int height;
    struct Node *left, *right;
} Node;

typedef enum { BST, AVL } TreeKind;
typedef enum { INSERTED, DUPLICATE, NO_MEMORY } InsertResult;

static int Height(const Node *root)
{
    return root ? root->height : 0;
}

static void UpdateHeight(Node *root)
{
    int left = Height(root->left);
    int right = Height(root->right);
    root->height = 1 + (left > right ? left : right);
}

static int Balance(const Node *root)
{
    return Height(root->left) - Height(root->right);
}

static Node *RotateRight(Node *a)
{
    Node *b = a->left;
    a->left = b->right;
    b->right = a;
    UpdateHeight(a);
    UpdateHeight(b);
    return b;
}

static Node *RotateLeft(Node *a)
{
    Node *b = a->right;
    a->right = b->left;
    b->left = a;
    UpdateHeight(a);
    UpdateHeight(b);
    return b;
}

static Node *Restore(Node *root, TreeKind kind)
{
    UpdateHeight(root);
    if (kind == AVL) {
        int balance = Balance(root);
        if (balance > 1) {
            if (Balance(root->left) < 0) {
                root->left = RotateLeft(root->left);
            }
            return RotateRight(root);
        }
        if (balance < -1) {
            if (Balance(root->right) > 0) {
                root->right = RotateRight(root->right);
            }
            return RotateLeft(root);
        }
    }
    return root;
}

static const Node *Search(const Node *root, int key)
{
    while (root && key != root->key) {
        root = key < root->key ? root->left : root->right;
    }
    return root;
}

static InsertResult Insert(Node **link, int key, TreeKind kind)
{
    Node *root = *link;
    if (!root) {
        Node *leaf = malloc(sizeof *leaf);
        if (!leaf) {
            return NO_MEMORY;
        }
        *leaf = (Node){.key = key, .height = 1};
        *link = leaf;
        return INSERTED;
    }
    if (key == root->key) {
        return DUPLICATE;
    }
    Node **child = key < root->key ? &root->left : &root->right;
    InsertResult result = Insert(child, key, kind);
    if (result == INSERTED) {
        *link = Restore(root, kind);
    }
    return result;
}

static bool Delete(Node **link, int key, TreeKind kind)
{
    Node *root = *link;
    if (!root) {
        return false;
    }
    if (key != root->key) {
        Node **child = key < root->key ? &root->left : &root->right;
        if (!Delete(child, key, kind)) {
            return false;
        }
    } else if (!root->left || !root->right) {
        *link = root->left ? root->left : root->right;
        free(root);
        return true;
    } else {
        Node *next = root->right;
        while (next->left) {
            next = next->left;
        }
        root->key = next->key;
        Delete(&root->right, next->key, kind);
    }
    *link = Restore(root, kind);
    return true;
}

static void PrintInorder(const Node *root)
{
    if (root) {
        PrintInorder(root->left);
        printf(" %d", root->key);
        PrintInorder(root->right);
    }
}

static void Destroy(Node *root)
{
    if (root) {
        Destroy(root->left);
        Destroy(root->right);
        free(root);
    }
}

int main(void)
{
    const int keys[] = {4, 2, 5, 1, 3};
    for (TreeKind kind = BST; kind <= AVL; ++kind) {
        Node *root = NULL;
        for (size_t i = 0; i < sizeof keys / sizeof keys[0]; ++i) {
            if (Insert(&root, keys[i], kind) != INSERTED) {
                Destroy(root);
                return EXIT_FAILURE;
            }
        }
        Delete(&root, 5, kind);
        printf("%s root=%d, inorder:", kind == BST ? "BST" : "AVL", root->key);
        PrintInorder(root);
        printf(", find(5)=%s\n", Search(root, 5) ? "yes" : "no");
        Destroy(root);
    }
    return EXIT_SUCCESS;
}
