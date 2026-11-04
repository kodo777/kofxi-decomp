#include "symbols.h"

typedef struct { char b[96]; } E96;
extern void FUN_00314ab0(void *a, E96 *b, float x, float y, float z);

/* FUN_00314da0 0x314DA0, 160 bytes */
void FUN_00314da0(void *a, E96 *p, unsigned n, float x, float y, float z)
{
    unsigned i = 0;
    E96 *q = p;
    if (n != 0) {
        do {
            FUN_00314ab0(a, q++, x, y, z);
            i++;
        } while (i < n);
    }
}
