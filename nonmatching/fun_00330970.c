/* NON-MATCHING best attempt: best 96.5%: only reg alloc left (target c=p->c in s2 though no call crosses its range, + sext copy s1; ours c in v0, 3 sq). Parked retry 2026-11-26, all no gain on the 96.4-96.5% structure: opt_propagation off (identical), register int c (identical), int c with (short)c at every call instead of a copy (identical), no_branch_likely on via gap.sh (92.1%, worse: target needs the bnel/beql), drawing tail as static inline draw(p, short b, short c) (94.8%, worse). Writing s0=p->b before s2=p->c in source gives the target's load order (lh c first, lh b in delay slot) at no % change. Permuter candidate (reg alloc) */
#include "symbols.h"

extern char s_3d189c[], s_3d18a8[], s_3d18b4[], s_3d18c0[], s_3d18cc[], s_3d18d8[], s_3d18e4[];
extern void FUN_00302c50(void *, int, int, int);
extern void FUN_00352ee0(int, int);

typedef struct {
    char pad0;
    signed char st;
    short b;
    short c;
} Slot;

typedef struct {
    char pad[16];
    Slot *p;
} Arg;

/* FUN_00330970 0x330970, 976 bytes */
static inline void draw(Slot *p, short s0, short s1)
{
    FUN_00302c50(s_3d189c, p->b, s1, -22457);
    if (g_gameMode == 8) {
        FUN_00302c50(s_3d189c, p->b, s1, -22457);
        FUN_00302c50(s_3d18e4, s0 + 64, s1, -22457);
        FUN_00302c50(s_3d18a8, s0 + 288, s1, -22457);
    } else if (g_gameMode == 7) {
        FUN_00352ee0(s0, s1);
    } else {
        FUN_00302c50(s_3d189c, p->b, s1, -22457);
        switch (g_1dde820) {
        case 0:
            FUN_00302c50(s_3d18b4, s0 + 64, s1, -22457);
            break;
        case 1: case 2: case 3: case 4: case 5: case 13:
            FUN_00302c50(s_3d18c0, s0 + 64, s1, -22457);
            break;
        case 7: case 8: case 9: case 10: case 11: case 12:
            FUN_00302c50(s_3d18d8, s0 + 64, s1, -22457);
            break;
        case 14: case 15: case 16: case 17:
            FUN_00302c50(s_3d18cc, s0 + 64, s1, -22457);
            break;
        }
        FUN_00302c50(s_3d18a8, s0 + 288, s1, -22457);
    }
}

void FUN_00330970(Arg *a)
{
    Slot *p = a->p;
    short s0;
    short s2;

    s0 = p->b;
    s2 = p->c;
    switch (p->st) {
    case 0:
        if (g_1dde818 == 1) {
            s2 = (short)(s2 + 6);
            if (s2 >= 16) {
                s2 = 16;
                g_1dde810 |= 1;
                p->st++;
            }
        }
        break;
    case 1:
        if (g_gameMode == 8) {
            switch (g_1dde818) {
            case 3: case 4: case 5: case 7:
                p->st++;
                break;
            }
        } else {
            switch (g_1dde820) {
            case 15: case 16: case 17: case 18:
                if (g_1dde818 >= 9)
                    p->st++;
                break;
            case 19:
                if (g_1dde818 == 9) {
                    p->st++;
                } else if (g_1dde818 >= 10) {
                    FUN_00155ca0();
                    return;
                }
                break;
            default:
                if (g_1dde818 >= 3)
                    p->st++;
                break;
            }
        }
        break;
    case 2:
        s2 = (short)(s2 - 6);
        if (s2 < -63) {
            g_1dde810 |= 1;
            FUN_00155ca0();
            return;
        }
        break;
    }
    p->b = s0;
    p->c = s2;
    draw(p, s0, s2);
}
