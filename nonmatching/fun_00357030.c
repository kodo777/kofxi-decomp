/* NON-MATCHING best attempt: best 68.2%: case1 side-index addressing (target separate lui/addiu base per field with precomputed me*0x248/op*0x248, b03 load hoisted into bnez delay slot) and case0 store order differ; tried Side pointers, byte-offset casts, hoisted offsets/pointer */
#include "symbols.h"
#include "scene.h"

extern unsigned char g_1dfbed2;
extern unsigned char g_1dfbf00;
extern unsigned char g_1dfbf14;
extern unsigned int g_1dfbee4;
extern unsigned int g_1dfbee8;
extern short g_1dfbf0c[];
extern char *FUN_0018a040(int i);

/* FUN_00357030 0x357030, 448 bytes */
int FUN_00357030(void)
{
    switch (g_1dfbed2) {
    case 0:
        g_1dfbf00 = 1;
        g_1dfbf14 = 0x40;
        g_1dfbee4 |= 0x1000000;
        g_1dfbee8 |= 1;
        g_1dfbf0c[g_9e9720 ^ 1] = 0x38;
        g_1dfbf0c[g_9e9720] = 0x21;
        g_1dfbed2 = g_1dfbed2 + 1;
        break;
    case 1:
        if (FUN_0018a040(g_9e9720 ^ 1)[0x4F0] & 0x80) {
            return 1;
        }
        {
            int me = g_9e9720;
            int op = me ^ 1;
            int g;
            int mo = me * 0x248;
            int oo = op * 0x248;
            if (*((unsigned char *)&g_sides[0].b07 + mo) == 0) {
                *(short *)((char *)&g_sides[0].member[0].s08 + oo + (*((unsigned char *)&g_sides[0].b03 + oo) << 5)) = 0x38;
            }
            *(int *)((char *)&g_sides[0].i38 + mo) = 0x230;
            *(int *)((char *)&g_sides[0].i3c + mo) = 0xE0;
            g = g_1d4d918;
            if ((g & 0x80) || (g & 0x40000)) {
                return 2;
            }
        }
        break;
    }
    return 0;
}
