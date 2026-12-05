#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

static bool InsertAfter(Node *prev, int value)
{
    Node *node = malloc(sizeof *node);
    if (node == NULL) {
        return false;
    }
    node->data = value;
    node->next = prev->next;
    prev->next = node;
    return true;
}

/* head 是头结点，数据元素的位序从 1 开始。 */
bool ListInsert(Node *head, size_t i, int value)
{
    if (i == 0) {
        return false;
    }
    Node *prev = head;
    for (size_t pos = 1; pos < i; ++pos) {
        prev = prev->next;
        if (prev == NULL) {
            return false;
        }
    }
    return InsertAfter(prev, value);
}

bool ListDelete(Node *head, size_t i, int *value)
{
    if (i == 0 || value == NULL) {
        return false;
    }
    Node *prev = head;
    for (size_t pos = 1; pos < i; ++pos) {
        prev = prev->next;
        if (prev == NULL) {
            return false;
        }
    }
    Node *node = prev->next;
    if (node == NULL) {
        return false;
    }
    *value = node->data;
    prev->next = node->next;
    free(node);
    return true;
}

const Node *GetNode(const Node *head, size_t i)
{
    if (i == 0) {
        return NULL;
    }
    const Node *node = head->next;
    while (node != NULL && i > 1) {
        node = node->next;
        --i;
    }
    return node;
}

const Node *LocateNode(const Node *head, int value)
{
    for (const Node *node = head->next; node != NULL; node = node->next) {
        if (node->data == value) {
            return node;
        }
    }
    return NULL;
}

size_t ListLength(const Node *head)
{
    size_t length = 0;
    for (const Node *node = head->next; node != NULL; node = node->next) {
        ++length;
    }
    return length;
}

void ListClear(Node *head)
{
    while (head->next != NULL) {
        Node *node = head->next;
        head->next = node->next;
        free(node);
    }
}

/* head 指向已初始化的空表，失败时释放本次建立的结点。 */
bool ListBuild(Node *head, const int values[], size_t n, bool append)
{
    Node *prev = head;
    for (size_t i = 0; i < n; ++i) {
        if (!InsertAfter(prev, values[i])) {
            ListClear(head);
            return false;
        }
        if (append) {
            prev = prev->next;
        }
    }
    return true;
}

int main(void)
{
    Node head = {0};
    const int values[] = {10, 30, 40};
    int removed;
    if (!ListBuild(&head, values, 3, true) ||
        !ListInsert(&head, 2, 20) ||
        !ListDelete(&head, 3, &removed)) {
        ListClear(&head);
        return EXIT_FAILURE;
    }
    const Node *second = GetNode(&head, 2);
    printf("position 2: %d\nremoved: %d\nlength: %zu\n",
           second->data, removed, ListLength(&head));
    printf("contains 30: %s\n", LocateNode(&head, 30) ? "yes" : "no");
    ListClear(&head);
    return EXIT_SUCCESS;
}
