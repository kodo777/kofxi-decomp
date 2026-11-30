#include "symbols.h"

extern void snd_startAfsRead();
extern int snd_pollAfsRead();
extern void FUN_001284a8();
extern void FUN_0044f2c0();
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
        snd_startAfsRead(g_35e200[idx], FUN_0044f2c0, g_3923d0[idx]);
        return 0;
    } else {
        if (snd_pollAfsRead(0, 0) == 0) {
            return 0;
        }
        FUN_001284a8(s_3dce38);
        return 1;
    }
}
