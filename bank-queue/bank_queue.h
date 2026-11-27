#ifndef BANK_QUEUE_H
#define BANK_QUEUE_H
#include "../queue/queue.h"

typedef struct {
    t_queue *general;
    t_queue *priority;
    int priority_in_sequence;
} t_bank_queue;

t_bank_queue *create_bank_queue();
int in_bank_queue(t_bank_queue*, char, char*);
char out_bank_queue(t_bank_queue*, char**);
void destroy_bank_queue(t_bank_queue*);

#endif