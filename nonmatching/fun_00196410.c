/* NON-MATCHING best attempt: best 99.9%: only t register (target v0, ours v1) in b[4]-15 andi pair; also tried int t no cast (CSE drops andi, -4 bytes), t computed inside && (lbu not hoisted, 97.1%), (t=(u16)t) recast, ushort t declared first, t before s0, no r local */
#include "symbols.h"

extern char *g_9bd148;
extern int g_9bd170;
extern int g_9bd0f0;
extern short FUN_00196ae0(void *a, void *b, int c);
extern void FUN_001969b0(void *a, void *b);
extern void FUN_00196f10(void *a);
extern void FUN_00197070(void *a);
extern short (*D_366040[])(void *a, void *b);

/* FUN_00196410 0x196410, 624 bytes */
int FUN_00196410(unsigned char *a, unsigned char *b)
{
    unsigned short t;
    unsigned short s0;
    short r;
    unsigned char *s1 = (unsigned char *) g_9bd0c8 + 0x58;

    if (FUN_00196ae0(a, b, *(short *) ((char *) g_9bd0c8 + 0x86)) == -1)
        return -1;
    s0 = a[4] - 15;
    t = b[4] - 15;
    if (s0 < 13 && t < 13) {
        if (D_366040[t](a, b) < 0)
            return -1;
        FUN_001969b0(a, b);
        if (g_9bd170 & 0x600c00) {
            if (!(g_9bd0f0 & 0x600c00) && ((unsigned char *) g_9bd0c8)[0x59] < 32) {
                ((unsigned char *) g_9bd0c8)[0x58] = 0;
                ((unsigned char *) g_9bd0c8)[0x59] = 0;
                ((unsigned char *) g_9bd0c8)[0x5b] = 0;
            }
            if (s0 >= 9) {
                unsigned short *p = (unsigned short *) (g_9bd148 + 0x90);
                if (*p & 4)
                    *p = *p | 2;
            }
        } else {
            unsigned short *p = (unsigned short *) (g_9bd148 + 0x90);
            if (*p & 4)
                *p = *p | 2;
        }
        return -1;
    }
    if (g_9bd0f0 & 0x600c00) {
        unsigned short *p;
        FUN_001969b0(a, b);
        p = (unsigned short *) (g_9bd148 + 0x90);
        if (*p & 4)
            *p = *p | 2;
        if (g_9bd0f0 & 0x300) {
            FUN_00196f10(p);
            FUN_00197070(s1);
        }
        return -1;
    }
    {
        unsigned short *p;
        FUN_001969b0(a, b);
        p = (unsigned short *) (g_9bd148 + 0x90);
        if (*p & 4)
            *p = *p | 2;
        if (g_9bd0f0 & 0x300) {
            FUN_00196f10(p);
            FUN_00197070(s1);
        }
        return -1;
    }
}
