#include "symbols.h"

typedef struct Node308670 {
    int f0;
    struct Node308670 *next;
    int data;
} Node308670;

int FUN_00129e28(int a, char *b);

/* fun_00308670 0x308670, 96 bytes */
/* desc: Searches the list at offset 4 for the name at key+0x15c and returns the matching data. */
int stage_findSiblingData(char *self, char *key)
{
    Node308670 *n;
    for (n = *(Node308670 **)(self + 4); n != 0; n = n->next) {
        if (FUN_00129e28(n->data, key + 0x15c) == 0) {
            return n->data;
        }
    }
    return 0;
}
