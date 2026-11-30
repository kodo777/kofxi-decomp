#include "symbols.h"

typedef struct SlotNode { int a; struct SlotNode *next; int c; int d; } SlotNode;
typedef struct SlotHead { SlotNode *head; int pad; } SlotHead;

extern SlotHead g_9eb8a4[];

/* heap_arenaClear 0x1A57F0, 128 bytes */
/* desc: Releases every block node of an arena and empties it. */
void heap_arenaClear(int *p)
{
    SlotNode *n = g_9eb8a4[*p].head;
    if (n != 0) {
        do {
            n->d = 0;
            n = n->next;
        } while (n != 0);
    }
    g_9eb8a4[*p].head = 0;
    *(int *)(g_9eb8a0 + *p * 8) = 0;
}
