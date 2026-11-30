#include "symbols.h"

typedef struct S1A {
    int f0;
    unsigned char f4, f5, f6, pad7[4], fB, fC, padD[5];
    short f12, f14;
    int f18;
    short f1C;
    short pad1E;
    int f20;
    short f24;
} S1A;

/* pad_updateVibration 0x1A2F50, 416 bytes */
/* desc: Counts down a port's vibration timers and sends the actuator values to the pad. */
void pad_updateVibration(S1A *p)
{
    if (g_9bea00[p->f4][0] != 0) {
        if (g_9cb258[p->f4 * 9] != 0 && p->f0 != 0) {
            if (p->f24-- > 0) {
                p->f5 = 0;
                p->fB = 1;
            } else {
                p->f24 = 0;
                p->f5 = 0;
                p->fB = 0;
            }
            if (p->f1C-- > 0) {
                short t = p->f12;
                unsigned short u = t;
                p->f12 = t - p->f14;
                if (p->f12 < 0)
                    p->f12 = 0;
                p->f6 = 1;
                p->fC = u & 0xffff;
            } else {
                p->f1C = 0;
                p->f6 = 1;
                p->fC = 0;
            }
        } else {
            if (p->f20 != 0 && p->f24-- > 0) {
                p->f5 = 0;
                p->fB = 1;
            } else {
                p->f20 = 0;
                p->f24 = 0;
                p->f5 = 0;
                p->fB = 0;
            }
            if (p->f18 != 0 && p->f1C-- > 0) {
                short t = p->f12;
                unsigned short u = t;
                p->f12 = t - p->f14;
                if (p->f12 < 0)
                    p->f12 = 0;
                p->f6 = 1;
                p->fC = u & 0xffff;
            } else {
                p->f18 = 0;
                p->f1C = 0;
                p->f6 = 1;
                p->fC = 0;
            }
        }
        FUN_0011da08(p->f4, 0, (char *)&p->fB);
    }
}
