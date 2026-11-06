#include "symbols.h"

extern unsigned char g_9bdb10;
extern unsigned char g_9bdaf8;
extern unsigned char g_9bdc9d[];
extern unsigned char g_9bdb53[];
extern unsigned char D_35E380[];

/* FUN_0014ccb0 0x14CCB0, 368 bytes */
unsigned char FUN_0014ccb0(void)
{
    int i;
    int s = 1;
    unsigned char *p;
    unsigned char a, b, c;

    if ((g_9bdb10 & 3) == 3) {
        for (i = 0; i < 4; i++) {
            if (g_sides[i].b0a == 1 && (g_9bdaf8 & (1 << i))) {
                s = i;
                break;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (g_sides[i].b0a != 1) {
                s = i;
                break;
            }
        }
    }
    p = g_9bdc9d + s * 0x248;
    a = p[0];
    b = p[0x20];
    c = p[0x40];
    if ((unsigned)(g_stageId - 15) < 2) {
        if (a == 0x12 || b == 0x12 || c == 0x12) return 0x25;
        if (a == 8 || b == 8 || c == 8) return 0x29;
    }
    return D_35E380[p[g_9bdb53[s * 0x248] << 5]];
}
