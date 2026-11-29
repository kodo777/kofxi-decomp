#include "symbols.h"

extern void FUN_00161040(void *p, void *q, unsigned char mode);

/* FUN_001614a0 0x1614A0, 208 bytes */
void FUN_001614a0(Actor *a, char *b, unsigned char mode)
{
    a->h00a = a->s000;
    a->h00c = a->s002;
    if (!(*(int *)(b + 8) & 0x92400)) {
        FUN_00161040(((short *)a), b, mode);
    }
    a->h00e = a->s000;
    a->h010 = a->s002;
    if (a->b030 & 3) {
        a->h03c = a->s000;
    }
    if (a->b031 & 3) {
        a->h03e = a->s002;
    }
    if ((*(unsigned char *)(b + 0x1f) & 0x80) == 0) {
        a->h012 = a->s000;
    }
    if ((*(unsigned char *)(b + 0x1f) & 0x40) == 0) {
        a->h014 = a->s002;
    }
}
