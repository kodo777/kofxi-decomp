#include "symbols.h"

typedef struct N9e { int pad0; struct N9e *next; int pad8; int kind; unsigned size; } N9e;
extern struct { N9e *head; int pad; } g_9eb8a4[];

/* heap_getArenaFreeStats 0x1A51F0, 128 bytes */
/* desc: Returns the total and largest free size of the arena selected by id. */
void heap_getArenaFreeStats(int *id, unsigned *total, unsigned *max)
{
    N9e *n = g_9eb8a4[*id].head;
    *total = 0;
    *max = 0;
    for (; n != 0; n = n->next) {
        if (n->kind == 1) {
            *total += n->size;
            if (*max < n->size)
                *max = n->size;
        }
    }
}
