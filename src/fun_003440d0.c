#include "symbols.h"

extern unsigned short g_1ddeae0;
extern int FUN_002ed5e0(int, int, void *, int);
extern void FUN_002ed718(int, void *, int, int);
extern void input_updateEdges(unsigned short, int);
extern void FUN_00346c60(int);

/* FUN_003440d0 0x3440D0, 256 bytes */
int FUN_003440d0(unsigned short *p)
{
    if (g_9e9478 & 0xFE000000) {
        g_1ddeae0 = *p;
        FUN_002ed718(0, &g_1ddeae0, 2, 0);
        if (FUN_002ed5e0(0, g_9e9490, &g_1ddeae0, 2) != 0) {
            input_updateEdges(g_1ddeae0, g_9e9490);
        }
        if (FUN_002ed5e0(0, g_9e9488, &g_1ddeae0, 2) != 0) {
            input_updateEdges(g_1ddeae0, g_9e9488);
            g_1de4310 = 0;
        } else {
            g_1de4310 += 1;
            if (g_1de4310 >= 600) {
                FUN_00346c60(9);
            }
        }
        return 1;
    }
    return 0;
}
