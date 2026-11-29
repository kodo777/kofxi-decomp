#include "symbols.h"

typedef struct NodeB { int f0; struct NodeB *next; unsigned char *rec; } NodeB;
typedef struct NodeK { int f0; struct NodeK *next; unsigned char *data; } NodeK;

extern NodeB *g_headB;
extern int g_1d347a0[];
extern int stage_findNode(int *a, unsigned char *b);
extern NodeK *stage_findSiblingByName(int *a, unsigned char *b);
extern int stage_findNodeById(int *a, int b);

/* stage_resolveSection8Nodes 0x308AD0, 160 bytes */
/* desc: Resolves each eighth section record's target node, by id for type 3 and by name otherwise. */
void stage_resolveSection8Nodes(void)
{
    NodeB *n = g_headB;
    if (n != 0) {
        do {
            if (*(int *)(n->rec + 0x28) == 3) {
                *(int *)(n->rec + 0x20) = stage_findNodeById(g_1d347a0, *(int *)(stage_findSiblingByName(g_1d347a0, n->rec)->data + 0x60));
            } else {
                *(int *)(n->rec + 0x20) = stage_findNode(g_1d347a0, n->rec);
            }
            n = n->next;
        } while (n != 0);
    }
}
