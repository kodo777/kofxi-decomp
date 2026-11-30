#include "symbols.h"

extern int FUN_002eda40(char *a, char *b);
extern void FUN_002099d0(void (*f)(void));
extern void FUN_0010f948(char *s, int v);
extern char s_1ddfe60[];
extern char s_1ddfe58[];
extern char s_405380[];
extern int g_3d9650;
extern unsigned short g_1dfbe96;

/* net_roomEnterStatusLoop 0x350AF0, 176 bytes */
/* desc: polls a status after the room enter request, logs changes, advances when it reaches 5 and aborts on timeout */
void net_roomEnterStatusLoop(void)
{
    int v = FUN_002eda40(s_1ddfe60, s_1ddfe58);
    if (v == 5) {
        g_1dfbe96 = 1200;
        FUN_002099d0(net_roomSendSeedLoop);
    }
    if (v != g_3d9650) {
        FUN_0010f948(s_405380, v);
        g_3d9650 = v;
    }
    g_1dfbe96 = g_1dfbe96 - 1;
    if (g_1dfbe96 == 0) {
        net_abortSession(9);
    }
}
