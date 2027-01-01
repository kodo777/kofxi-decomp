#include "symbols.h"
/* the original's K&R-style declaration (no prototype), evidenced by call sites with 2 and 3 arguments (snd_pollBankLoad 0x14BB50
   passes a third); the definition's file had a prototype (snd_pollAfsRead passes an unsigned short without zero-extending it) */
extern void snd_startAfsRead();
extern int snd_pollAfsRead();        /* K&R-style too (an int file id passed as is) */
extern void FUN_00886cc0(void);

extern unsigned char  g_35e078;
extern unsigned short g_35e1f0[];
extern int            g_392220[];
extern int            g_415d08;
extern char s_3dced0[];
extern char s_3dce38[];

/* snd_pollCommonBankLoad 0x14BD50, 256 bytes */
/* desc: Asynchronously loads the indexed sound bank unless it is already current and returns 1 when finished. */
int snd_pollCommonBankLoad(unsigned char a)
{
    int i = a;
    if (g_35e078 == i) {
        return 1;
    }
    if (g_415d08 == 0) {
        snd_startAfsRead(g_35e1f0[i], FUN_00886cc0);
        debug_printf(s_3dced0, i, g_392220[i]);
        g_35e078 = 0xF0;
        return 0;
    }
    if (snd_pollAfsRead(g_35e1f0[i], FUN_00886cc0) == 0) {
        return 0;
    }
    g_35e078 = a;
    debug_printf(s_3dce38);
    return 1;
}
