#include "symbols.h"
extern void FUN_00886cc0(void);

extern unsigned char  g_35e078;
extern unsigned short g_35e1f0[];
extern int            g_392220[];
extern int            g_415d08;
extern char s_3dced0[];
extern char s_3dce38[];
extern void snd_startAfsRead(unsigned short, void (*)(void));
extern int snd_pollAfsRead(unsigned short, void (*)(void));
extern void FUN_001284a8(char *, ...);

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
        FUN_001284a8(s_3dced0, i, g_392220[i]);
        g_35e078 = 0xF0;
        return 0;
    }
    if (snd_pollAfsRead(g_35e1f0[i], FUN_00886cc0) == 0) {
        return 0;
    }
    g_35e078 = a;
    FUN_001284a8(s_3dce38);
    return 1;
}
