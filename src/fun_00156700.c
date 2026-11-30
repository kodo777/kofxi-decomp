#include "symbols.h"

#include "sidework.h"

extern char g_9b4070[];
extern unsigned char g_9b4071, g_9b4072, g_9b4073, g_9b4078;
extern int g_9b407c;

typedef struct FadeEnt {
    unsigned char mode;
    char pad[35];
} FadeEnt;

extern FadeEnt g_9b4080[];

/* fx_opEndScreenDim 0x156700, 528 bytes */
/* desc: script op: drops the per-side dim counter; when all are zero restores fade colours and actor flags and clears the state */
int fx_opEndScreenDim(unsigned char *a, char *p)
{
    int i;
    int all = 1;
    unsigned char acc;
    unsigned char *e;
    char *c;

    switch (*a) {
    case 1:
        g_9b4070[(*(unsigned *)(p + 0xdc) & 0xc) >> 2] -= 1;
        break;
    default:
        g_9b4070[(*(unsigned *)(p + 0xdc) & 0xc) >> 2] = 0;
        break;
    }
    if (g_9b4080[(*(unsigned *)(p + 0xdc) & 0xc) >> 2].mode != 0) {
        gfx_setFadeColors(0xff000000, 0xff000000, 0xff000000);
        g_9b4080[(*(unsigned *)(p + 0xdc) & 0xc) >> 2].mode = 0;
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
        stage_setEnabled(1);
        side_setActorsFlag100(1);
        g_9b4070[0] = 0;
        g_9b4078 = 0;
        g_9b407c = 0;
        g_9b4080[0].mode = 0;
        g_9b4071 = 0;
        g_sideWork[0].b10 = 0;
        g_sideWork[0].i14 = 0;
        g_sideWork[0].b18 = 0;
        g_9b4072 = 0;
        g_sideWork[1].b10 = 0;
        g_sideWork[1].i14 = 0;
        g_sideWork[1].b18 = 0;
        g_9b4073 = 0;
        g_sideWork[2].b10 = 0;
        g_sideWork[2].i14 = 0;
        g_sideWork[2].b18 = 0;
    }
    for (i = 0, acc = 0, e = (unsigned char *)g_9b4070; i < 4; i++, e += 0x24) {
        acc |= e[8];
        if (acc == 0) {
            g_9bd9c0 = 0;
        }
    }
    g_9bd9c8 = acc;
    return 2;
}
