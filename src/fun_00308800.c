#include "symbols.h"

typedef struct Node308800 {
    int f0;
    struct Node308800 *next;
    int data;
} Node308800;

int FUN_00129e28(int a, int b);

/* fun_00308800 0x308800, 96 bytes */
/* desc: Returns the node in the list at offset 4 whose name matches. */
Node308800 *stage_findSiblingByName(char *self, int key)
{
    Node308800 *n;
    for (n = *(Node308800 **)(self + 4); n != 0; n = n->next) {
        if (FUN_00129e28(n->data, key) == 0) {
            return n;
        }
    }
    return 0;
}
