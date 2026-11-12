/* NON-MATCHING best attempt: best 93.7%: first if/else emits bne+fallthrough instead of beq/b-with-delay-slot; first loop lacks nop after break; second loop base 0x9b4070+8 vs ours. Tried if/else order, compare vs s0 var, ternary, struct vs byte stride */
#include "symbols.h"

typedef struct FxE {
    char a;
    char pad0[3];
    int b;
    char c;
    char pad1[27];
} FxE;

extern char g_9b4070[];
extern FxE g_9b4078[];
extern void FUN_001527b0(int);
extern void FUN_00156450(int);

/* FUN_00156700 0x156700, 528 bytes */
int FUN_00156700(unsigned char *a, char *p)
{
    int i;
    int all = 1;
    unsigned char acc;
    unsigned char *e;
    char *c;

    if (*a == all) {
        g_9b4070[(*(unsigned *)(p + 0xdc) & 0xc) >> 2] -= 1;
    } else {
        g_9b4070[(*(unsigned *)(p + 0xdc) & 0xc) >> 2] = 0;
    }
    if (*((unsigned char *)&g_9b4078[(*(unsigned *)(p + 0xdc) & 0xc) >> 2].c) != 0) {
        gfx_setFadeColors(0xff000000, 0xff000000, 0xff000000);
        g_9b4078[(*(unsigned *)(p + 0xdc) & 0xc) >> 2].c = 0;
    }
    c = g_9b4070;
    for (i = 0; i < 4; i++, c++) {
        if (*c > 0) {
            all = 0;
            break;
        }
    }
    if (all) {
        gfx_setFadeColors(0xff000000, 0xff000000, 0xff000000);
        FUN_001527b0(1);
        FUN_00156450(1);
        g_9b4070[0] = 0;
        g_9b4078[0].a = 0;
        g_9b4078[0].b = 0;
        g_9b4078[0].c = 0;
        g_9b4070[1] = 0;
        g_9b4078[1].a = 0;
        g_9b4078[1].b = 0;
        g_9b4078[1].c = 0;
        g_9b4070[2] = 0;
        g_9b4078[2].a = 0;
        g_9b4078[2].b = 0;
        g_9b4078[2].c = 0;
        g_9b4070[3] = 0;
        g_9b4078[3].a = 0;
        g_9b4078[3].b = 0;
        g_9b4078[3].c = 0;
    }
    acc = 0;
    e = (unsigned char *)g_9b4070;
    for (i = 0; i < 4; i++, e += 0x24) {
        acc |= e[8];
        if (acc == 0) {
            g_9bd9c0 = 0;
        }
    }
    g_9bd9c8 = acc;
    return 2;
}
