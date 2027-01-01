#include "symbols.h"
/* the original's K&R-style declaration (no prototype), evidenced by call sites with 2 and 3 arguments (snd_pollBankLoad 0x14BB50
   passes a third); the definition's file had a prototype (snd_pollAfsRead passes an unsigned short without zero-extending it) */
extern void snd_startAfsRead();
extern int snd_pollAfsRead();        /* K&R-style too (an int file id passed as is) */

extern int g_415d08;
extern unsigned short g_3921f0[];
extern int g_392150[];
extern char s_3dce38[];
extern char s_3dceb0[];

/* snd_pollStageBankLoad 0x14BA80, 208 bytes */
/* desc: Starts an async read of the stage's sound bank, then polls it and returns 1 when finished. */
int snd_pollStageBankLoad(signed char a)
{
    if (g_415d08 == 0) {
        int i = a;
        snd_startAfsRead(g_3921f0[i], g_44f2c0);
        debug_printf(s_3dceb0, i, g_392150[i]);
        return 0;
    }
    if (snd_pollAfsRead(g_3921f0[a], g_44f2c0) == 0) {
        return 0;
    }
    debug_printf(s_3dce38);
    return 1;
}
