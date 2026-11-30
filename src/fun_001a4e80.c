#include "symbols.h"

typedef struct PNode {
    struct PNode *prev;
    struct PNode *next;
    int key;
    int used;
    int size;
} PNode;

void pool_freeBlockCoalesce(int key);
void heap_memmove(int dst, int src, int size);

/* heap_relocateBlock 0x1A4E80, 160 bytes */
/* desc: Frees a block, reallocates the same size first-fit and moves the contents there. */
int heap_relocateBlock(int key)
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
    heap_memmove(p, key, size);
    return p;
}
