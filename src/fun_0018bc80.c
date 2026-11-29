#include "symbols.h"
#include "challenge.h"

extern int actor_getAttackParam(int a, int b, int c);

/* actor_getAttackBaseDamage 0x18BC80, 992 bytes */
/* desc: Reads the attack's damage parameter for the given hit kind and applies challenge overrides and flag multipliers. */
int actor_getAttackBaseDamage(int a0, int mask, int a2, int mode, int a4)
{
    int v;
    int i;
    switch (mode) {
    case 0:
        v = (short)actor_getAttackParam(a0, a2, 2);
        if (g_gameMode == 7) {
            if (g_challenge.flags & 0x80000000) {
                if ((unsigned short)a0 == 16 && !(g_challenge.w0c & 0x80000000)) v = 0;
            }
            if (g_challenge.flags & 0x2000000) {
                if ((unsigned char)a4 == g_9e9720 && g_sides[g_9e9720].b07 < 2) v = 0;
            }
            if (g_challenge.flags & 0x8000000) {
                if ((unsigned short)a0 == 0x2c && !(g_challenge.w0c & 0x8000000)) v = 0;
            }
        }
        break;
    case 1:
        v = (short)actor_getAttackParam(a0, a2, 3);
        if (g_gameMode == 7) {
            if (g_challenge.flags & 0x80000000) {
                if ((unsigned short)a0 == 16 && !(g_challenge.w0c & 0x80000000)) v = 0;
            }
            if (g_challenge.flags & 0x2000000) {
                if ((unsigned char)a4 == g_9e9720 && g_sides[g_9e9720].b07 < 2) v = 0;
            }
            if (g_challenge.flags & 0x8000000) {
                if ((unsigned short)a0 == 0x2c && !(g_challenge.w0c & 0x8000000)) v = 0;
            }
        }
        break;
    case 2:
    case 3:
        v = (short)actor_getAttackParam(a0, a2, 8);
        if (g_gameMode == 7) {
            if (v) g_challenge.flags |= 0x40000;
            if (g_challenge.flags & 0x20000) v = 0;
        }
        break;
    default:
        v = (short)actor_getAttackParam(a0, a2, 2);
        break;
    }
    for (i = 0; i < 32; i++) {
        if (mask & (1 << i)) {
            switch (i) {
            case 0: v *= 1.25f; v = (short)v; break;
            case 2: v *= 1.125f; v = (short)v; break;
            case 11: v *= 1.125f; v = (short)v; break;
            case 26: v *= 1.5f; v = (short)v; break;
            }
        }
    }
    return v;
}
