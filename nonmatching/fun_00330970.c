/* NON-MATCHING best attempt: best 96.5%: control flow now matches (switch p->st written case 0,1,2 -> CW compares 2,1,0; case 1 inner chains are switches: g_1dde818 case 3,4,5,7 and g_1dde820 case 15-18 / 19 / default). Only reg alloc left: target keeps c=p->c in callee-saved s2 for its whole life plus sext copy s1 (4 sq, frame 0x50); ours keeps c in v0 and only the sext in s-reg (3 sq, 0x40, 960 vs 968 bytes). Tried with this structure: short c + short copy, short c used directly (no copy), int c + short copy: all identical. Permuter candidate (reg alloc) */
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
    int s2;
    short s1;

    s2 = p->c;
    s0 = p->b;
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
    s1 = s2;
    p->c = s2;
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
