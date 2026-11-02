#include "symbols.h"

typedef struct N30D380 {
    int pad0;
    int pad4;
    void *next;
    int padC;
    int *sub;
} N30D380;

void FUN_0030d300(void *a, void *b, int c);

/* FUN_0030d380 0x30D380, 80 bytes */
void FUN_0030d380(void *a, N30D380 *n, int kind, int c)
{
    n->sub[9] |= 0x10000000;
    if (kind == 2) {
        if (n->next != 0) {
            FUN_0030d300(a, n->next, c);
        }
    }
}
