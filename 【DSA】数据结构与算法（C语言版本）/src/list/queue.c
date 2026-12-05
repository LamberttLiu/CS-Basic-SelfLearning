#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

enum { QUEUE_SLOTS = 5 };
typedef struct {
    int data[QUEUE_SLOTS];
    size_t front;
    size_t rear;
} CircularQueue;

static size_t NextIndex(size_t i)
{
    return (i + 1) % QUEUE_SLOTS;
}

bool CircularEnqueue(CircularQueue *queue, int value)
{
    size_t next = NextIndex(queue->rear);
    if (next == queue->front) {
        return false;
    }
    queue->data[queue->rear] = value;
    queue->rear = next;
    return true;
}

bool CircularPeek(const CircularQueue *queue, int *value)
{
    if (queue->front == queue->rear || value == NULL) {
        return false;
    }
    *value = queue->data[queue->front];
    return true;
}

bool CircularDequeue(CircularQueue *queue, int *value)
{
    if (!CircularPeek(queue, value)) {
        return false;
    }
    queue->front = NextIndex(queue->front);
    return true;
}

typedef struct LinkNode {
    int data;
    struct LinkNode *next;
} LinkNode;

typedef struct {
    LinkNode head;
    LinkNode *rear;
} LinkQueue;

void LinkInit(LinkQueue *queue)
{
    queue->head.next = NULL;
    queue->rear = &queue->head;
}

bool LinkEnqueue(LinkQueue *queue, int value)
{
    LinkNode *node = malloc(sizeof *node);
    if (node == NULL) {
        return false;
    }
    node->data = value;
    node->next = NULL;
    queue->rear->next = node;
    queue->rear = node;
    return true;
}

bool LinkPeek(const LinkQueue *queue, int *value)
{
    if (queue->head.next == NULL || value == NULL) {
        return false;
    }
    *value = queue->head.next->data;
    return true;
}

bool LinkDequeue(LinkQueue *queue, int *value)
{
    if (!LinkPeek(queue, value)) {
        return false;
    }
    LinkNode *node = queue->head.next;
    queue->head.next = node->next;
    if (queue->head.next == NULL) {
        queue->rear = &queue->head;
    }
    free(node);
    return true;
}

void LinkClear(LinkQueue *queue)
{
    int value;
    while (LinkDequeue(queue, &value)) {
        /* 逐个释放数据结点。 */
    }
}

int main(void)
{
    CircularQueue ring = {0};
    int first;
    if (!CircularEnqueue(&ring, 10) || !CircularEnqueue(&ring, 20) ||
        !CircularDequeue(&ring, &first) || !CircularEnqueue(&ring, 30)) {
        return EXIT_FAILURE;
    }
    int value;
    printf("circular: %d", first);
    while (CircularDequeue(&ring, &value)) {
        printf(" %d", value);
    }
    putchar('\n');

    LinkQueue queue;
    LinkInit(&queue);
    if (!LinkEnqueue(&queue, 10) || !LinkEnqueue(&queue, 20) ||
        !LinkDequeue(&queue, &first) || !LinkEnqueue(&queue, 30)) {
        LinkClear(&queue);
        return EXIT_FAILURE;
    }
    printf("linked: %d", first);
    while (LinkDequeue(&queue, &value)) {
        printf(" %d", value);
    }
    putchar('\n');
    return EXIT_SUCCESS;
}
