#include "symbols.h"

/* net_lobbyMenuLoop 0x34B420, 272 bytes */
extern int FUN_001a3420(int, int, int);
extern int menu_stepIndexUpDown(int, unsigned char, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_00343580(void *);
extern char FUN_0034c240[];
extern char FUN_0034c870[];
extern char FUN_0034cb30[];
extern char FUN_003487c0[];

/* desc: Four-item lobby menu that opens one of the room screens or leaves on cancel. */
void net_lobbyMenuLoop(void)
{
    unsigned int pad = FUN_001a3420(3, 2, 0) & 0xFFFF;
    unsigned short b;
    int r = menu_stepIndexUpDown(4, g_1de4378, pad) & 0xFF;
    b = pad;
    g_1de4378 = r;
    g_1dfbe90 = r;
    if (b & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        switch (g_1de4378) {
        case 0:
        case 1:
            FUN_00343580(FUN_0034c240);
            break;
        case 2:
            FUN_00343580(FUN_0034c870);
            break;
        case 3:
            FUN_00343580(FUN_0034cb30);
            break;
        }
    }
    if (b & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        FUN_00343580(FUN_003487c0);
    }
}
