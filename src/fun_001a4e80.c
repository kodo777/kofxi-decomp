#include "symbols.h"

typedef struct PNode {
    struct PNode *prev;
    struct PNode *next;
    int key;
    int used;
    int size;
} PNode;

void pool_freeBlockCoalesce(int key);
void FUN_001a4a10(int dst, int src, int size);

/* FUN_001a4e80 0x1A4E80, 160 bytes */
int FUN_001a4e80(int key)
{
    PNode *n = (PNode *)g_9eb8f0;
    int size = 0;
    int p;

    for (; n != 0; n = n->next) {
        if (n->key == key) {
            size = n->size;
            break;
        }
    }
    pool_freeBlockCoalesce(key);
    if (size == 0)
        return 0;
    p = heap_allocFirstFit64(size);
    FUN_001a4a10(p, key, size);
    return p;
}
