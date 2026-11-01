#include "symbols.h"

extern struct { signed char i; char pad[0x247]; } g_9bdb53[]; /* 0x9BDB53, stride 0x248 */

typedef struct { char pad[0x158]; short a, b; char pad2[0x1c]; short c, d; char pad3[0x1c]; short e, f; char pad4[0x248-0x19c]; } SideX;

/* FUN_0033ac10 0x33AC10, 288 bytes */
void FUN_0033ac10(void)
{
    signed char i;
    int s;
    SideX *p;
    SideX *q;
    signed char j;

    if (g_9cb244 != 3) {
        i = 0;
        p = (SideX *)g_sides;
        do {
            p->b = 0x70;
            p->a = 0x70;
            p->d = 0x70;
            i++;
            p->c = 0x70;
            p->f = 0x70;
            p->e = 0x70;
            p++;
        } while (i < 2);
    } else {
        q = (SideX *)g_sides;
        j = 0;
        do {
            q->b = 0x70;
            q->a = 0x70;
            q->d = 0x70;
            j++;
            q->c = 0x70;
            q->f = 0x70;
            q->e = 0x70;
            q++;
        } while (j < 2);
        if (g_9cb240 == 0 && g_9cb241 != 0xB) {
            s = (signed char)(g_9e9748 ^ 1);
            *(short *)(g_9bdcaa + s * 0x248 + (g_9bdb53[s].i << 5)) = -1;
        }
    }
}
