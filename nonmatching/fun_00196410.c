/* NON-MATCHING best attempt: best 99.9%: only t register (target v0, ours v1) in b[4]-15 andi pair. Retry 2026-11-26 tried: static inline kind() helper for both (no change), register t (no change), int t (andi CSE'd, -4 bytes), t=b[4] uchar + recast twice (-4 bytes), int s0 (99.8%: t moves to v0 but lbu regs swap), int s0 declared first (same 99.8%), t before s0 with int s0 (back to 99.9%). Earlier: t inside && 97.1%, recasts, decl order, no r local */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define FUN_00196ae0 FUN_00196ae0_shared_h
#define FUN_00196f10 FUN_00196f10_shared_h
#define FUN_00197070 FUN_00197070_shared_h
#include "symbols.h"
#undef FUN_00196ae0
#undef FUN_00196f10
#undef FUN_00197070

extern char *g_9bd148;
extern int g_9bd170;
extern int g_9bd0f0;
extern short FUN_00196ae0(void *a, void *b, int c);
extern void FUN_001969b0(void *a, void *b);
extern void FUN_00196f10(void *a);
extern void FUN_00197070(void *a);
extern short (*D_366040[])(void *a, void *b);

static inline unsigned short kind(unsigned char *p)
{
    return p[4] - 15;
}

/* FUN_00196410 0x196410, 624 bytes */
int FUN_00196410(unsigned char *a, unsigned char *b)
{
    register unsigned short t;
    unsigned short s0;
    short r;
    unsigned char *s1 = (unsigned char *) g_9bd0c8 + 0x58;

    if (FUN_00196ae0(a, b, *(short *) ((char *) g_9bd0c8 + 0x86)) == -1)
        return -1;
    s0 = kind(a);
    t = kind(b);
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
