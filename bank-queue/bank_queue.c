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
