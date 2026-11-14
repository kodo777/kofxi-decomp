/* NON-MATCHING best attempt: best 97.0%: cases 0-4 match; case 5 (last, nested lookup T(T(s0,9),7)) target folds base+9/base+7 into separate lui/addiu (D_0035C559/D_0035C557) with different regs, ours uses one base; jump table @81 not named jtbl_003DC590 (--rodata 0x3dc590 0x3dc5a0, 24-byte table, following string blocks owning it); x/s0 as unsigned int, inner lookups unmasked R() */
#include "symbols.h"

extern int FUN_00131e40(int player, int id, int flag);

#define T(i, k) (((unsigned char *)g_35c550)[(unsigned short)(i) * 10 + (k)])

#define R(i, k) (((unsigned char *)g_35c550)[(i) * 10 + (k)])

#define STEP(a, b)                    \
    do {                              \
        x = T(s0, a);                 \
        s0 = x;                       \
        if (s1 == x) {                \
            x = R(R(x, a), b);        \
            s0 = x;                   \
            s1 = x;                   \
        }                             \
    } while (FUN_00131e40(player, x, 0))

/* FUN_00132290 0x132290, 832 bytes */
unsigned short FUN_00132290(int player, unsigned short id, int mode)
{
    unsigned short s1 = id;
    unsigned int s0 = id;
    unsigned int x;

    switch (mode) {
    case 0:
        STEP(6, 9);
        break;
    case 1:
        STEP(7, 9);
        break;
    case 2:
        STEP(8, 7);
        break;
    case 3:
        STEP(9, 7);
        break;
    case 4:
        do {
            s0 = (unsigned short)(48.0f * rand_unitFloat());
        } while (FUN_00131e40(player, s0, 1));
        break;
    case 5:
        for (;;) {
            s0 = T(s0, 9);
            if (s1 == s0) {
                s0 = R(R(s0, 9), 7);
                break;
            }
            if (!FUN_00131e40(player, s0, 1))
                break;
        }
        break;
    }
    return s0;
}
