#include "symbols.h"
#include "actor.h"

extern void FUN_0031f480(void);

/* FUN_001618e0 0x1618e0, 208 bytes */
void FUN_001618e0(void)
{
    int i;
    int j;
    Side *s;
    int **pp;
    Actor *a;

    FUN_0031f480();
    s = g_sides;
    for (i = 0; i < 4; i++) {
        j = 0;
        pp = (int **)s;
        for (; j < 3; j++) {
            if (pp[30] != 0) {
                a = (Actor *)pp[30][4];
                if (a->flags490 & 0x2000) {
                    a->flags490 = a->flags490 | 0x1000;
                } else {
                    a->flags490 = a->flags490 & ~0x1000;
                }
                if (((short *)a)[1] < 0x2a0) {
                    a->flags490 = a->flags490 | 0x2000;
                } else {
                    a->flags490 = a->flags490 & ~0x2000;
                }
            }
            pp++;
        }
        s++;
    }
}
