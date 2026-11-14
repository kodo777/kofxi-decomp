/* NON-MATCHING best attempt: best 97.3%: return type unsigned int fixed the epilogue mask (move v0,s0); case 5 nested lookup still uses one CSE'd base, target rematerializes base+9/base+7 (D_0035C559/D_0035C557) with v0 clobbered; tried pointer-arith g+7+..*10, struct Ent10 .f9/.f7 view, 2D-array cast view: all same code. Untried: real 2D global decl, goto/found-label structure, case-5 index in its own local, permuter */
#include "symbols.h"

extern int FUN_00131e40(int player, int id, int flag);

typedef struct {
    unsigned char pad[7];
    unsigned char f7;
    unsigned char f8;
    unsigned char f9;
} Ent10;

#define g_35c550_2d (*(unsigned char (*)[][10])g_35c550)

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
unsigned int FUN_00132290(int player, unsigned short id, int mode)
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
                s0 = g_35c550_2d[g_35c550_2d[s0][9]][7];
                break;
            }
            if (!FUN_00131e40(player, s0, 1))
                break;
        }
        break;
    }
    return s0;
}
