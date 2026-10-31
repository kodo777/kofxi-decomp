#include "symbols.h"

typedef struct SlotNode { int a; struct SlotNode *next; int c; int d; } SlotNode;
typedef struct SlotHead { SlotNode *head; int pad; } SlotHead;

extern SlotHead g_9eb8a4[];

/* FUN_001a57f0 0x1A57F0, 128 bytes */
void FUN_001a57f0(int *p)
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
