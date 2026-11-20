/* NON-MATCHING best attempt: best 96.3%: unchanged after 6 more attempts. Target keeps dead branch-likely delay-slot copies in EVERY block (also the tail move a0,s0 before FUN_0017f860/FUN_0017e810) and does not tail-merge the 0x18/0x20 zero stores, so it looks like a function-wide setting, not source structure. Tried: int-returning static inline for the 0x4000 block (85.4%, return value not folded); void inline helper for the loop with return instead of break (96.3%, same bytes); goto end instead of the early return (96.3%); #pragma opt_dead_code off (88.1%); #pragma peephole off (87.7%, adds sign-extends). Next: other CW pragmas (opt_common_subs/opt_lifetimes/optimization_level per function), or check if 0x18xxxx neighbours keep dead copies too */
#include "symbols.h"
#include "scene.h"

extern void FUN_0017e790(char *, char *);
extern void FUN_0017e800(char *);
extern void FUN_0017e810(char *);
extern void FUN_0017f860(char *, unsigned short);
extern void FUN_00182d40(char *, int);

#define I(o, off) (*(int *)((o) + (off)))

static inline void wake(char *o)
{
    unsigned int s = ((unsigned int)I(o, 0xdc) & 0xc) >> 2;
    int n = g_sides[s].b05;
    int i;
    for (i = 0; i < n; i++) {
        int *p = g_sides[s].memberPtr[(&g_sides[s].b28)[i]];
        if (p != 0) {
            if (!(*(unsigned char *)(p[4] + 0x4f0) & 0x80)) {
                switch (i) {
                case 1: I(o, 0x498) |= 0x200000; return;
                case 2: I(o, 0x498) |= 0x400000; return;
                }
                return;
            }
        }
    }
}

/* FUN_001829d0 0x1829D0, 656 bytes */
void FUN_001829d0(char *arg)
{
    char *o = *(char **)(arg + 0x10);
    int f;
    FUN_0017e790(o, arg);
    f = I(o, 0x530);
    if (f & 0xc0) {
        if (f & 0x40) {
            if (I(o, 0x1c) == 0) {
                I(o, 0x18) = 0;
                I(o, 0x20) = 0;
                goto next;
            }
            I(o, 0x530) = f & ~0xc0;
            goto next;
        }
        I(o, 0x18) = 0;
        I(o, 0x20) = 0;
    }
next:
    if (I(o, 0x538) & 0x4000) {
        signed char t = *(signed char *)(o + 0x57c);
        if (t <= -1) return;
        *(signed char *)(o + 0x57c) = t - 1;
        if (t == 0) {
            *(unsigned char *)(o + 0xf6) = 14;
            *(short *)(o + 0xf2) = 0xad;
            *(unsigned char *)(o + 0x4f0) |= 0x10;
        } else if (*(signed char *)(o + 0x57c) & 2) {
            FUN_0017e800(o);
            if (*(signed char *)(o + 0x57c) == 30) {
                wake(o);
            }
        }
    } else {
        FUN_0017e800(o);
    }
    if (I(o, 0x538) & 0xc0) {
        FUN_0017f860(o, ((unsigned int)I(o, 0x538) >> 6) * 4 & 0xc);
    } else {
        FUN_0017f860(o, 0);
    }
    if (I(o, 0x538) & 0x100) {
        *(short *)(o + 2) = 0x2a0;
        I(o, 0x538) &= ~0x100;
    }
    if (I(o, 0x538) & 0x200) {
        char *a = *(char **)(o + 0x518);
        if (a != 0) {
            *(short *)(a + 2) = 0x2a0;
            I(a, 0x538) &= ~0x200;
        }
    }
    if (!(I(o, 0x494) & 0x8000000)) {
        FUN_00182d40(o, 0);
    }
    FUN_0017e810(o);
}
