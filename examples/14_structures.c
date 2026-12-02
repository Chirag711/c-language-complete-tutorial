#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

static bool push(Node **top, int value)
{
    Node *node = malloc(sizeof *node);
    if (node == NULL) {
        return false;
    }
    *node = (Node){.value = value, .next = *top};
    *top = node;
    return true;
}

static bool pop(Node **top, int *value)
{
    Node *node = *top;
    if (node == NULL) {
        return false;
    }
    *value = node->value;
    *top = node->next;
    free(node);
    return true;
}

enum { QUEUE_CAPACITY = 3 };

typedef struct {
    int values[QUEUE_CAPACITY];
    size_t head;
    size_t length;
} Queue;

static bool enqueue(Queue *queue, int value)
{
    if (queue->length == QUEUE_CAPACITY) {
        return false;
    }
    size_t tail = (queue->head + queue->length) % QUEUE_CAPACITY;
    queue->values[tail] = value;
    ++queue->length;
    return true;
}

static bool dequeue(Queue *queue, int *value)
{
    if (queue->length == 0) {
        return false;
    }
    *value = queue->values[queue->head];
    queue->head = (queue->head + 1) % QUEUE_CAPACITY;
    --queue->length;
    return true;
}

int main(void)
{
    Node *top = NULL;
    int value;
    if (!push(&top, 10) || !push(&top, 20)) {
        while (pop(&top, &value)) {
            /* Release the nodes already allocated. */
        }
        return EXIT_FAILURE;
    }
    while (pop(&top, &value)) {
        printf("stack:%d\n", value);
    }

    Queue queue = {0};
    if (!enqueue(&queue, 1) || !enqueue(&queue, 2) || !enqueue(&queue, 3)
        || enqueue(&queue, 99) || !dequeue(&queue, &value) || value != 1
        || !enqueue(&queue, 4)) {
        return EXIT_FAILURE;
    }
    while (dequeue(&queue, &value)) {
        printf("queue:%d\n", value);
    }
    return EXIT_SUCCESS;
}
