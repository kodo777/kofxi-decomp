#include "symbols.h"

extern unsigned char g_1dfbed2;
extern int g_1dfbee8;
extern int g_1dfbef4;
extern unsigned char *FUN_0018a040(int i);
extern void FUN_00354160(void);

/* FUN_003571f0 0x3571F0, 416 bytes */
void FUN_003571f0(void)
{
    unsigned char st = g_1dfbed2;
    unsigned char *o;
    unsigned char k;

    switch (st) {
    case 0:
        g_1dfbed2 = st + 1;
        break;
    case 1:
        if (g_sceneId == 0x303)
            g_1dfbed2 = st + 1;
        break;
    case 2:
        o = FUN_0018a040(g_9e9720 ^ 1);
        k = g_sides[g_9e9720 ^ 1].member[g_sides[g_9e9720 ^ 1].b03].m01;
        if (k == 4) {
            if (o[0xF7] == 0) {
                obj_dispatchFlagHandlers((int *)o, 8);
                g_1dfbee8 = 10;
                g_1dfbef4 = 2;
            }
        } else if (k == 2) {
            if (o[0xF7] == 0)
                obj_dispatchFlagHandlers((int *)o, 0x5000000);
        } else {
            if (o[0xF7] == 0) {
                obj_dispatchFlagHandlers((int *)o, 2);
                g_1dfbee8 = 0;
            }
        }
        g_sides[g_9e9720 ^ 1].i38 = 560;
        g_sides[g_9e9720 ^ 1].i3c = 224;
        break;
    }
    FUN_00354160();
}
