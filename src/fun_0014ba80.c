#include "symbols.h"

extern int g_415d08;
extern unsigned short g_3921f0[];
extern int g_392150[];
extern char s_3dce38[];
extern char s_3dceb0[];
extern void FUN_0044f2c0(void);
extern void FUN_001284a8(char *, ...);
extern void snd_startAfsRead(unsigned short, void *);
extern int snd_pollAfsRead(unsigned short, void *);

/* snd_pollStageBankLoad 0x14BA80, 208 bytes */
/* desc: Starts an async read of the stage's sound bank, then polls it and returns 1 when finished. */
int snd_pollStageBankLoad(signed char a)
{
    if (g_415d08 == 0) {
        int i = a;
        snd_startAfsRead(g_3921f0[i], FUN_0044f2c0);
        FUN_001284a8(s_3dceb0, i, g_392150[i]);
        return 0;
    }
    if (snd_pollAfsRead(g_3921f0[a], FUN_0044f2c0) == 0) {
        return 0;
    }
    FUN_001284a8(s_3dce38);
    return 1;
}
