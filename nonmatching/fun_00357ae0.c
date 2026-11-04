/* NON-MATCHING best attempt: best 94.6%: 8 bytes short; only instruction scheduling/ordering of lui/addiu constants in cases 1-2 differs (target has li 0x230 before lui 0x1000, g_9bdb57 base addiu later). Tried local s=g_1dfbed2, break vs return 0, (a||b) for return pairs, signed compare, nested ifs */
#include "symbols.h"

extern char g_9bdb8c[];
extern char g_9bdb74[];
extern char g_9bdb76[];

#define SW(base, i) (*(int *)((char *)(base) + (i)))

/* FUN_00357ae0 0x357AE0, 736 bytes */
int FUN_00357ae0(void)
{
    int o;
    unsigned char t;
    unsigned char s = g_1dfbed2;

    switch (s) {
    case 0:
        g_1dfbef4 = 0;
        g_1dfbed2 = s + 1;
        break;
    case 1:
        o = g_9e9720 * 0x248;
        SW(g_9bdb88, o) = 0x230;
        SW(g_9bdb8c, o) = 0xe0;
        if (g_1dfbee0 & 0x10000000) {
            if (g_1dfbee0 & 0x20000000) {
                t = g_9bdb57[o];
                if (t >= 2) {
                    g_1dfbef4 = t;
                    g_1dfbed2 = s + 1;
                }
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 2;
        if (*(unsigned short *)(g_9bdb74 + o) + *(unsigned short *)(g_9bdb76 + o) > 0) return 2;
        break;
    case 2:
        o = g_9e9720 * 0x248;
        SW(g_9bdb88, o) = 0x230;
        SW(g_9bdb8c, o) = 0xe0;
        t = g_9bdb57[o];
        if ((int)g_1dfbef4 < (int)t) {
            g_1dfbed2 = s + 1;
            if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 1;
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 2;
        if (t == 0) g_1dfbed2 = 0;
        break;
    case 3:
        o = g_9e9720 * 0x248;
        SW(g_9bdb88, o) = 0x230;
        SW(g_9bdb8c, o) = 0xe0;
        if (g_9bdb57[o] == 0) return 1;
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 1;
        break;
    }
    return 0;
}
