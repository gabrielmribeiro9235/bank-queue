#include<stdio.h>
#include<stdlib.h>
#include"queue.h"

t_queue* create_queue(int max) {
    if (max <= 0) {
        return NULL;
    }

    t_queue *queue = malloc(sizeof(t_queue));

    if (queue == NULL) {
        return NULL;
    }

    queue->items = malloc(sizeof(char*) * max);

    if (queue->items == NULL) {
        free(queue);
        return NULL;
    }

    queue->begin = 0;
    queue->end = -1;
    queue->size = 0;
    queue->max = max;

    return queue;
}

void destroy(t_queue *queue) {
    if (queue == NULL) {
        return;
    }

    free(queue->items);
    free(queue);
}

int is_empty(t_queue *queue) {
    return queue == NULL || queue->size == 0;
}

int is_full(t_queue *queue) {
    return queue == NULL || queue->size == queue->max;
}

int size(t_queue *queue) {
    return queue == NULL ? 0 : queue->size;
}

int in(t_queue *queue, char *elem) {
    if (is_full(queue)) {
        return 0;
    }

    queue->end = (queue->end + 1) % queue->max;
    queue->items[queue->end] = elem;
    queue->size++;

    return 1;
}

int out(t_queue *queue, char **elem) {
    if (is_empty(queue) || elem == NULL) {
        return 0;
    }

    *elem = queue->items[queue->begin];
    queue->begin = (queue->begin + 1) % queue->max;
    queue->size--;

    return 1;
}
