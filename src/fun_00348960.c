#include "symbols.h"

/* a category of the lobby menu (0x28 bytes) */
typedef struct {
    int on;                     /* 0x00 selectable */
    int b;
    char name[32];
} Ent348960;

extern Ent348960 *g_3d4068;
extern char D_3D58D0[];
extern char D_3D5900[];
extern unsigned short pad_readButtons(int, int, int);
extern unsigned char menu_moveCursorByTable(void *, unsigned char, unsigned short);
extern void FUN_0014e3f0(int, int);
extern void net_startScreenExit(void (*fn)(void));
extern void net_categoryQuitConfirmInit(void);
extern void net_optionMenuInit(void);
extern void net_lobbyMenuInitTop(void);
extern void FUN_0034cd10(void);
extern void FUN_00348af0(void);

/* FUN_00348960 0x348960, 400 bytes */
/* desc: Lobby category menu input: cursor over the four top buttons (-4..-1) and the categories; triangle quits, circle opens the
 * button's screen or a selectable category. */
void FUN_00348960(void)
{
    unsigned short k = pad_readButtons(3, 2, 0);
    char *t;
    unsigned char i = g_1dedd90 + 4;

    t = D_3D58D0;
    if (g_3d4068[5].on) {
        t = D_3D5900;
    }
    g_1dedd90 = menu_moveCursorByTable(t, i, k) - 4;
    if (k & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        net_startScreenExit(net_categoryQuitConfirmInit);
        return;
    }
    if (k & 0x2000) {
        if (g_1dedd90 < 0) {
            FUN_0014e3f0(0x126, 0);
            if (g_1dedd90 == -4) {
                net_startScreenExit(net_optionMenuInit);
            }
            if (-3 == g_1dedd90) {
                net_startScreenExit(net_lobbyMenuInitTop);
            }
            if (g_1dedd90 == -2) {
                net_startScreenExit(FUN_0034cd10);
            }
            if (g_1dedd90 == -1) {
                net_startScreenExit(net_categoryQuitConfirmInit);
            }
            return;
        }
        if ((*(g_1dedd90 + g_3d4068)).on) {
            FUN_0014e3f0(0x126, 0);
            net_startScreenExit(FUN_00348af0);
        }
        return;
    }
}
