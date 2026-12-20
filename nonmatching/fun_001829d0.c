/* NON-MATCHING best attempt: no further gain beyond 96.3%: swept all opt_* boolean pragmas individually and dead_code/propagation/etc. pairs, optimization_level 0..4, -O4,s/-O4/-O3,p, plus explicit else/goto/merged-condition and switch-case shapes; none keeps the 6 dead branch-likely copies (best still 632 bytes vs target 656). */
/* NON-MATCHING best attempt: best 96.3%: only diff is 6 dead branch-likely delay-slot copies kept by the target (li -193, sw 0x18, 2x lw 0x498, 2x move a0,s0), ours 632 vs 656 bytes. optsweep hint no_branch_likely on is a false lead (86.4%: target really uses beql). Also no gain: opt_returnloopdepthinstatementvalue on (96.3%), opt_repositioncode on (40.4%), opt_propagation off (94.0%), loop inlined into the body with direct goto tail from every exit (96.3%), diagnostic real return in the switch (93.9%, still no copies, so a return in a loop/switch is not the trigger here). Next: compare with matched neighbours 0x182xxx for a file-wide flag, or other pragma pairs (opt_dead_code off + peephole on etc.) */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_stepAnimAndMove FUN_0017e790_shared_h
#define actor_queueDraw FUN_0017e800_shared_h
#define actor_finishFrameUpdate FUN_0017e810_shared_h
#include "symbols.h"
#undef actor_stepAnimAndMove
#undef actor_queueDraw
#undef actor_finishFrameUpdate
#include "scene.h"

extern void actor_stepAnimAndMove(char *, char *);
extern void actor_queueDraw(char *);
extern void actor_finishFrameUpdate(char *);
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

/* FUN_001829d0 0x1829D0, 656 bytes
 * best 96.3%: the only diffs are 6 dead branch-likely delay-slot copies the target keeps (after b / before the
 * beqzl targets); ours drops them. Not fixed by: no_branch_likely on (86.4%), opt_returnloopdepthinstatementvalue on
 * (96.3%), opt_repositioncode on (40.4%), opt_propagation off (94.0%), direct goto tail from every loop/switch exit
 * (96.3%), a real return in the switch (93.9%, still 632 bytes). */
void FUN_001829d0(char *arg)
{
    char *o = *(char **)(arg + 0x10);
    int f;
    actor_stepAnimAndMove(o, arg);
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
            actor_queueDraw(o);
            if (*(signed char *)(o + 0x57c) == 30) {
                unsigned int s = ((unsigned int)I(o, 0xdc) & 0xc) >> 2;
                int n = g_sides[s].b05;
                int i;
                for (i = 0; i < n; i++) {
                    int *p = g_sides[s].memberPtr[(&g_sides[s].b28)[i]];
                    if (p != 0) {
                        if (!(*(unsigned char *)(p[4] + 0x4f0) & 0x80)) {
                            switch (i) {
                            case 1: I(o, 0x498) |= 0x200000; goto tail;
                            case 2: I(o, 0x498) |= 0x400000; goto tail;
                            }
                            goto tail;
                        }
                    }
                }
            }
        }
    } else {
        actor_queueDraw(o);
    }
tail:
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
    actor_finishFrameUpdate(o);
}
