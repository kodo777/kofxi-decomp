#include "symbols.h"


typedef struct { char pad[0x158]; short a, b; char pad2[0x1c]; short c, d; char pad3[0x1c]; short e, f; char pad4[0x248-0x19c]; } SideX;

/* practice_resetMemberSubValues 0x33AC10, 288 bytes */
/* desc: Resets the values at member offsets 0x0C and 0x0E to 0x70 for both sides, marking the dummy's point member with -1 under
 * option o4 == 3. */
void practice_resetMemberSubValues(void)
{
    signed char i;
    int s;
    SideX *p;
    SideX *q;
    signed char j;

    if (g_practice.o4 != 3) {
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
        if (g_practice.o0 == 0 && g_practice.o1 != 0xB) {
            s = (signed char)(g_9e9748 ^ 1);
            g_sides[s].member[(signed char)g_sides[s].b03].guardGauge = -1;
        }
    }
}
