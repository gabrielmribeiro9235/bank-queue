#include<stdio.h>
#include<stdlib.h>
#include"queue.h"
#define INITIAL_SIZE 10

static int increase_queue_size(t_queue *queue) {
    if (queue == NULL) {
        return 0;
    }

    char **new_items = malloc(sizeof(char*) * queue->max * 2);

    if (new_items == NULL) {
        return 0;
    }

    int new_end = -1;
    int new_begin = 0;

    for (int i = 0; i < queue->size; i++) {
        int current_index = (queue->begin + i) % queue->max;
        new_items[++new_end] = queue->items[current_index];
    }

    queue->begin = new_begin;
    queue->end = new_end;
    queue->max *= 2;
    free(queue->items);
    queue->items = new_items;

    return 1;
}

t_queue* create_queue() {
    t_queue *queue = malloc(sizeof(t_queue));

    if (queue == NULL) {
        return NULL;
    }

    queue->items = malloc(sizeof(char*) * INITIAL_SIZE);

    if (queue->items == NULL) {
        free(queue);
        return NULL;
    }

    queue->begin = 0;
    queue->end = -1;
    queue->size = 0;
    queue->max = INITIAL_SIZE;

    return queue;
}

void destroy(t_queue *queue) {
    if (queue == NULL) {
        return;
    }

    char *elem;
    while (out(queue, &elem)) {
        free(elem);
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
    if (is_full(queue) && !increase_queue_size(queue)) {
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
