/* NON-MATCHING best attempt: best 82.3%: unsigned int g_1dfbe80 + FUN_0034a7d0(long) fixes the lwu arg. Remaining: CW always loads volatile g_3d4098 before g_1dfbe80 (both operand orders of E()); count reload via s0 root base only with volatile Grp *root (then 78.3%, also volatile g_1dfbe80 did not change the g_3d4098-first order). Untried: g_3d4098 non-volatile cast at use, index in a local temp before the add, NameEnt* typed global */
#include "symbols.h"

extern unsigned int g_1dfbe80;
extern void FUN_0034a990(void);
extern void FUN_0034abe0(void);
extern int FUN_0034a7d0(long);
extern unsigned char FUN_0034a4e0(void *a);
extern void FUN_0020d6c0(void *dst, void *src);
extern void FUN_002099d0(void (*fn)(void));

typedef struct Grp {
    int pad0;
    int count;
    char pad8[0xdc];
    int n;
    char padE8[0x330 - 0xe8];
} Grp;
extern Grp g_1dedddc0;

#define E() (g_1dfbe80 * 0x22 + g_3d4098)

/* FUN_0034aa00 0x34AA00, 432 bytes */
void FUN_0034aa00(void)
{
    Grp *root = &g_1dedddc0;
    Grp *g;
    int i, j;
    char *it;
    for (i = 0, g = root; i < root->count; i++, g++) {
        it = (char *)g;
        for (j = 0; j < g->n; j++, it += 0x94) {
            FUN_0020d6c0(E() + 2, it + 0x110);
            if (FUN_0034a7d0(g_1dfbe80) != 0) {
                if (*(unsigned short *)(E() + 2) != 0xffff) {
                    *E() = 1;
                    *(E() + 1) = FUN_0034a4e0(E() + 2);
                    g_1dfbe80++;
                }
            }
        }
    }
    if (g_1dfbe90 < 4) {
        g_1dfbe90++;
        FUN_002099d0(FUN_0034a990);
        return;
    }
    FUN_002099d0(FUN_0034abe0);
}
