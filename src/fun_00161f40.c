#include "symbols.h"

extern unsigned char *aft_getWork(unsigned int a);

struct E { unsigned short v; unsigned short pad[5]; };
struct S { unsigned char pad[0x20]; struct E e[74]; };

/* aft_start 0x161F40, 240 bytes */
/* desc: fills the AFT control work parameters and resets its 74 history entries */
int aft_start(int a0, short a1, short a2, short a3, short a4, int a5)
{
    unsigned char *p = aft_getWork(a0);
    if (p != 0) {
        int i;
        struct S *q = (struct S *)p;
        *(short *)(p + 4) = a2;
        *(short *)(p + 6) = a3;
        *(short *)(p + 8) = 1;
        *(short *)(p + 12) = 0;
        *(short *)(p + 10) = a4;
        *(short *)(p + 14) = a1;
        p[16] = 0;
        *(short *)(p + 18) = 0;
        *(short *)(p + 20) = 0;
        for (i = 0; i < 74; i++) {
            q->e[i].v = 0xffff;
        }
        if (a5 != 0) {
            p[16] |= 2;
        }
    }
    return 0;
}
