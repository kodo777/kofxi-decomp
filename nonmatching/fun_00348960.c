/* NON-MATCHING best attempt: best 94.9%: unsigned char cur before the if + else-if is still best. Parked tier 20261215 tried: early return in the 0x4000 block instead of else (94.9, identical code: the dead andi 0x2000 copy still missing), ternary name + (unsigned char)(g+4) inline in the call (84.0: branch before g load, 400 bytes), int cur through a cast prototype with unsigned char param (91.1, becomes jalr). Left: entry order (D_3D58D0 addr first, then g_1dedd90, then g_3d4068), andi a1 in the beqz delay slot, dead andi 0x2000 after the 0x4000 block's b */
#include "symbols.h"

struct Ent348 { int a; char pad[0x24]; };
struct Root348 { char pad[0xC8]; int unkC8; };

extern struct Root348 *g_3d4068;
extern int pad_readButtons(int, int, int);
extern int menu_moveCursorByTable(void *, int, int);
extern void FUN_0014e3f0(int, int);
extern void net_startScreenExit(void *);
extern char D_3D58D0[];
extern char D_3D5900[];
extern void net_categoryQuitConfirmInit(void);
extern void net_optionMenuInit(void);
extern void net_lobbyMenuInitTop(void);
extern void FUN_0034cd10(void);
extern void FUN_00348af0(void);

/* FUN_00348960 0x348960, 400 bytes */
void FUN_00348960(void)
{
    int pad = pad_readButtons(3, 2, 0) & 0xFFFF;
    char *name = D_3D58D0;
    int sel;
    unsigned char cur = g_1dedd90 + 4;
    if (g_3d4068->unkC8 != 0) name = D_3D5900;
    sel = (unsigned char)menu_moveCursorByTable(name, cur, pad) - 4;
    g_1dedd90 = sel;
    if ((unsigned short)pad & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        net_startScreenExit((void *)net_categoryQuitConfirmInit);
    } else if ((unsigned short)pad & 0x2000) {
        if (sel < 0) {
            FUN_0014e3f0(0x126, 0);
            if (g_1dedd90 == -4) net_startScreenExit((void *)net_optionMenuInit);
            if (g_1dedd90 == -3) net_startScreenExit((void *)net_lobbyMenuInitTop);
            if (g_1dedd90 == -2) net_startScreenExit((void *)FUN_0034cd10);
            if (g_1dedd90 == -1) net_startScreenExit((void *)net_categoryQuitConfirmInit);
        } else if (((struct Ent348 *)g_3d4068)[sel].a != 0) {
            FUN_0014e3f0(0x126, 0);
            net_startScreenExit((void *)FUN_00348af0);
        }
    }
}
