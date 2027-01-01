#include "symbols.h"
/* the original's K&R-style declaration (no prototype), evidenced by call sites with 2 and 3 arguments (snd_pollBankLoad 0x14BB50
   passes a third); the definition's file had a prototype (snd_pollAfsRead passes an unsigned short without zero-extending it) */
extern void snd_startAfsRead();
extern int snd_pollAfsRead();        /* K&R-style too (an int file id passed as is) */

extern char s_3dce38[];
extern int g_415d08;
extern int g_415d38;
extern unsigned short g_35e200[];
extern int g_3923d0[];

/* snd_pollBankLoad 0x14BB50, 224 bytes */
/* desc: starts an async read of a sound bank chosen by type, then polls it; returns 1 when finished */
int snd_pollBankLoad(unsigned char a, unsigned char b)
{
    unsigned short idx;

    if (g_415d08 == 0) {
        switch (a) {
        case 7:
            idx = b & 0xf;
            break;
        case 4:
            idx = 16;
            break;
        case 5:
            idx = 17;
            break;
        case 6:
            idx = 18;
            break;
        default:
            return 1;
        }
        g_415d38 = g_3923d0[idx];
        snd_startAfsRead(g_35e200[idx], g_44f2c0, g_3923d0[idx]);
        return 0;
    } else {
        if (snd_pollAfsRead(0, 0) == 0) {
            return 0;
        }
        debug_printf(s_3dce38);
        return 1;
    }
}
