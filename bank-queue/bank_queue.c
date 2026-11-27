#include<stdlib.h>
#include"bank_queue.h"

t_bank_queue* create_bank_queue() {
    t_bank_queue *bank_queue = malloc(sizeof(t_bank_queue));
    if (bank_queue == NULL) {
        return NULL;
    }

    bank_queue->general = create_queue();
    if (bank_queue->general == NULL) {
        free(bank_queue);
        return NULL;
    }

    bank_queue->priority = create_queue();
    if (bank_queue->priority == NULL) {
        destroy(bank_queue->general);
        free(bank_queue);
        return NULL;
    }

    bank_queue->priority_in_sequence = 0;

    return bank_queue;
}

int in_bank_queue(t_bank_queue *bank_queue, char type, char *name) {
    if (bank_queue == NULL || name == NULL) {
        return 0;
    }

    if (type == 'g') {
        return in(bank_queue->general, name);
    } else if (type == 'p') {
        return in(bank_queue->priority, name);
    } else {
        return 0;
    }
}

char out_bank_queue(t_bank_queue *bank_queue, char **elem) {
    if (bank_queue == NULL || elem == NULL) {
        return '\0';
    }

    if (!is_empty(bank_queue->general) && (bank_queue->priority_in_sequence >= 3 || is_empty(bank_queue->priority))) {
        out(bank_queue->general, elem);
        bank_queue->priority_in_sequence = 0;
        return 'g';
    }

    if (!is_empty(bank_queue->priority)) {
        out(bank_queue->priority, elem);
        bank_queue->priority_in_sequence++;
        return 'p';
    }

    return '\0';
}

void destroy_bank_queue(t_bank_queue *bank_queue) {
    if (bank_queue == NULL) {
        return;
    }

    destroy(bank_queue->general);
    destroy(bank_queue->priority);
    free(bank_queue);
}
