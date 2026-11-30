#include "symbols.h"
extern void FUN_0011cad0(int);
extern int FUN_0011cf28(int, int, void *);
extern int FUN_0011d3f0(int, int);
extern int FUN_0011d818(int, int, int, int);
extern int FUN_0011d950(int, int, int, int);
extern void FUN_00101150(int, int);
extern char g_9beb40[], g_9bea40[], g_9e9600[];
extern short g_9e95f0[2][4], g_9e95e0[2][4];
extern unsigned char g_9bea18[2][4], g_9bea10[2][4], g_9bea08[2][4];

/* pad_initAll 0x1A1F40, 656 bytes */
/* desc: Boot-time pad init: opens both ports, waits for completion, clears per-port state arrays and sets default key configs and
 * vibration. */
void pad_initAll(void)
{
    int i, j, r, busy;
    FUN_0011cad0(0);
    while (FUN_0011cf28(0, 0, g_9beb40) != 1) {}
    while (FUN_0011cf28(1, 0, g_9bea40) != 1) {}
    do {
        busy = 0;
        switch (FUN_0011d3f0(0, 0)) { case 1: case 5: case 7: busy = 1; break; default: break; }
        switch (FUN_0011d3f0(1, 0)) { case 1: case 5: case 7: busy = 1; break; default: break; }
    } while (busy);
    if (FUN_0011d818(0, 0, 4, -1)) { while (FUN_0011d950(0, 0, 1, 3) != 1) {} }
    if (FUN_0011d818(1, 0, 4, -1)) { while (FUN_0011d950(1, 0, 1, 3) != 1) {} }
    FUN_001272d8(g_9e9600, 0, 0x100);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            g_9e95f0[i][j] = 0;
            g_9e95e0[i][j] = 0;
            g_9bea18[i][j] = 0;
            g_9bea10[i][j] = 0;
            g_9bea08[i][j] = 0;
            g_9bea00[i][j] = 0;
        }
        pad_setDefaultKeyConfig(i);
    }
    pad_initVibration();
    FUN_00101150(0, 0);
}
