#include "symbols.h"
#include "practice.h"

extern unsigned short *actor_getCharBattleTable(int a, int b);

/* desc: Reads an entry of battle sub-table 1 and returns its low or high byte according to game mode, practice settings and play
 * style. */
short actor_getDamageTableValue(int a, int b, int c)
{
    unsigned short *t;
    unsigned short v;

    t = actor_getCharBattleTable(b & 0xff, 1);
    if (t != 0) {
        v = t[c & 0xff];
        if (g_gameMode == 8) {
            if (g_practice.o0 == 0 && g_practice.o1 == 11 || g_practice.o0 == 2) {
                return v & 0xff;
            }
            return (v >> 8) & 0xff;
        } else if (a & 0x100) {
            return (v >> 8) & 0xff;
        } else if (g_gameMode == 7) {
            return v & 0xff;
        } else if (g_settings.playStyle == 1) {
            return (v >> 8) & 0xff;
        } else if (g_settings.playStyle == 3) {
            return (v >> 8) & 0xff;
        }
        return v & 0xff;
    }
    return 0;
}
