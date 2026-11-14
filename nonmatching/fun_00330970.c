/* NON-MATCHING best attempt: best 72.0%: target keeps 4 callee-saved regs (p=s3, s2 short, s1=sext(s2) copy, s0) with p->st switch order 2,1,0; ours coalesces s1/s2 (3 regs, 900 vs 968 bytes). Tried short/int s2, register hints, s1=p->c=s2 chain, switch vs if-chain, jump table rodata 0x404670-0x4046c0 (cases 0,1-5/13,6 skip,7-12,14-17) */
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
void FUN_00330970(Arg *a)
{
    Slot *p = a->p;
    short s0;
    register short s2;
    register short s1;

    s2 = p->c;
    s0 = p->b;
    switch (p->st) {
    case 2:
        s2 = (short)(s2 - 6);
        if (s2 < -63) {
            g_1dde810 |= 1;
            FUN_00155ca0();
            return;
        }
        break;
    case 1:
        if (g_gameMode == 8) {
            if (g_1dde818 == 7 || g_1dde818 == 5 || g_1dde818 == 4 || g_1dde818 == 3)
                p->st++;
        } else if (g_1dde820 == 19) {
            if (g_1dde818 == 9) {
                p->st++;
            } else if (g_1dde818 >= 10) {
                FUN_00155ca0();
                return;
            }
        } else if (g_1dde820 == 18 || g_1dde820 == 17 || g_1dde820 == 16 || g_1dde820 == 15) {
            if (g_1dde818 >= 9)
                p->st++;
        } else {
            if (g_1dde818 >= 3)
                p->st++;
        }
        break;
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
    }
    p->b = s0;
    s1 = p->c = s2;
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
