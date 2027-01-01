#include "symbols.h"
/* the original's K&R-style declaration (no prototype), evidenced by call sites with 2 and 3 arguments (snd_pollBankLoad 0x14BB50
   passes a third); the definition's file had a prototype (snd_pollAfsRead passes an unsigned short without zero-extending it) */
extern void snd_startAfsRead();
extern int snd_pollAfsRead();        /* K&R-style too (an int file id passed as is) */

extern int g_415d08;
extern int g_415d00;
extern unsigned long long g_415d50[];
extern unsigned char g_415d80[];
extern unsigned short g_35e110[];
extern char s_3dce00[], s_3dce20[], s_3dce38[], s_3dce50[];

/* snd_pollMemberBankLoad 0x14B550, 480 bytes */
/* desc: Asynchronously loads one member's character sound bank, reusing a loaded one, and returns 1 when finished. */
int snd_pollMemberBankLoad(unsigned short a, int b, int c)
{
    unsigned short i;
    int n;

    a = a & 0x3f;
    if ((int)a >= 48) {
        debug_printf(s_3dce00, a);
        a = 48;
    }
    for (i = 0; i < 6; i++) {
        if (g_415d80[i] == (unsigned short)a) {
            g_415d80[b & 0xff] = a;
            g_415d50[b & 0xff] = g_415d50[i];
            debug_printf(s_3dce50, (unsigned short)a);
            return 1;
        }
    }
    if (g_415d08 == 0) {
        snd_startAfsRead(g_35e110[(unsigned short)a], g_415d48);
        debug_printf(s_3dce20, c & 0xff, (unsigned short)a, g_392090[(unsigned short)a]);
        return 0;
    }
    if (snd_pollAfsRead(g_35e110[(unsigned short)a], g_415d48) == 0)
        return 0;
    n = g_415d00 << 11;
    debug_printf(s_3dce38);
    {
        g_415d80[(unsigned char)b] = a;
        g_415d50[(unsigned char)b] = (unsigned int)g_415d48;
        g_415d48 += (int)(long long)n;
    }
    return 1;
}
