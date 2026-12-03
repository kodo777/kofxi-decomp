#include "symbols.h"
#include "../include/scene.h"

#pragma opt_unroll_loops off
/* side_applyPendingTaskStates 0x17DB00, 160 bytes */
/* desc: For both sides, applies a pending request by setting the side task's handler from a table and clearing its state bytes. */
void side_applyPendingTaskStates(void)
{
    int i;
    unsigned char f;
    Side *s;
    unsigned char *p;
    int *a;
    unsigned char *b;

    f = 0xFF;
    f &= g_9bb830[0];
    f &= g_9bb831;
    if (f & 0x80) {
        i = 0;
        s = g_sides;
        p = g_9bb830;
        for (; i < 2; i++) {
            a = *(int **)((char *)s + 0x68);
            *p &= 0x7F;
            a[2] = g_363c40[*p];
            p++;
            s = (Side *)((char *)s + 0x248);
            b = (unsigned char *)a[4];
            b[1] = 0;
            b[2] = 0;
            b[3] = 0;
        }
    }
}
