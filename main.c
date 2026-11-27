#include<stdio.h>
#include<stdlib.h>
#include"./bank-queue/bank_queue.h"

int main() {
    t_bank_queue *bank_queue = create_bank_queue();
    if (bank_queue == NULL) {
        printf("Erro ao inicializar a fila bancária\nSaindo do programa.");
        return 1;
    }

    printf("Insira o tipo de fila (\"g\" para geral, \"p\" para prioridade) e em sequência o nome do cliente.\n");
    printf("Caso queira chamar um cliente, digite \"s\" (para parar o programa, digite \"f\"):\n");

    char **result = NULL;
    int capacity = 0;
    int count = 0;

    while (1) {
        char type;
        scanf(" %c", &type);

        if (type == 'f') {
            break;
        }

        if (type == 's') {
            if (count == capacity) {
                int new_capacity = capacity == 0 ? 1 : capacity * 2;
                char **new = realloc(result, (capacity == 0 ? 1 : capacity * 2) * sizeof(char*));

                if (new == NULL) {
                    printf("Falha crítica ao tentar chamar um cliente que está na fila.\n");
                    continue;
                }

                capacity = new_capacity;
                result = new;
            }

            char *out;
            char type = out_bank_queue(bank_queue, &out);

            if (type == '\0') {
                continue;
            }

            result[count++] = out;
        } else {
            char *name = calloc(100, sizeof(char));

            scanf(" %99[^\n]", name);

            if (name[0] == '\0' || !in_bank_queue(bank_queue, type, name)) {
                free(name);
            }
        }
    }

    for (int i = 0; i < count; i++) {
        printf("%s\n", result[i]);
        free(result[i]);
    }

    destroy_bank_queue(bank_queue);
    free(result);

    return 0;
}
