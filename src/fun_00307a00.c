#include "symbols.h"

typedef struct Item307a00 {
    char pad[0x20];
    char name[1];
} Item307a00;

typedef struct Node307a00 {
    int f0;
    struct Node307a00 *next;
    Item307a00 *item;
} Node307a00;

int FUN_00129e28(char *a, char *b);

/* stage_findChildByName 0x307A00, 144 bytes */
/* desc: Returns the n-th entry with a matching name in the list at offset 8 of a stage data node. */
Item307a00 *stage_findChildByName(char *self, char *key, int n)
{
    Node307a00 *node;
    for (node = *(Node307a00 **)(self + 8); node != 0; node = node->next) {
        if (FUN_00129e28(node->item->name, key) == 0) {
            if (n != 0) {
                n--;
            } else {
                return node->item;
            }
        }
    }
    return 0;
}
