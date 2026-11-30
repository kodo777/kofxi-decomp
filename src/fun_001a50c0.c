#include "symbols.h"

typedef struct Node {
    int pad0;
    struct Node *next;
    int pad8;
    int kind;
    unsigned int size;
} Node;

/* desc: Walks the heap block list and returns the total and largest size of the blocks of kind 1. */
void heap_getFreeStats(unsigned int *total, unsigned int *max) {
    Node *n = (Node *)g_9eb8f0;
    *total = 0;
    *max = 0;
    while (n != 0) {
        if (n->kind == 1) {
            *total = *total + n->size;
            if (*max < n->size) {
                *max = n->size;
            }
        }
        n = n->next;
    }
}
