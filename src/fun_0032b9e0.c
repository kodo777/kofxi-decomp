#include "symbols.h"

typedef struct {
    char pad[564];
    int v234;
    char pad2[628 - 568];
    unsigned char flags;
} S32B9E0;

/* FUN_0032b9e0 0x32B9E0, 64 bytes */
int FUN_0032b9e0(int a, S32B9E0 *p)
{
    if (p->flags & 4) {
        p->v234 = a;
        p->flags &= 0xFB;
        p->flags |= 2;
    } else {
        p->flags &= 0xFD;
    }
    return 0x80;
}
