#include "symbols.h"

extern int g_415d08;
extern int g_415d48;
extern unsigned long long g_415d50, g_415d58, g_415d60, g_415d68, g_415d70, g_415d78;
extern unsigned char g_415d80, g_415d81, g_415d82, g_415d83, g_415d84, g_415d85;
extern void FUN_005072c0();
extern void FUN_001b04a0(int a);
extern void snd_resetSideCharaBanks(int a);

/* snd_resetMemberBanks 0x14AF50, 192 bytes */
/* desc: Closes any pending read, resets the six member bank entries to empty and resets the side character banks. */
void snd_resetMemberBanks(void)
{
    unsigned long long v;
    if (g_415d08 != 0) {
        FUN_001b04a0(g_415d08);
        g_415d08 = 0;
    }
    g_415d48 = (int)FUN_005072c0;
    v = (unsigned int)(int)FUN_005072c0;
    g_415d80 = 0xFF;
    g_415d50 = v;
    g_415d81 = 0xFF;
    g_415d58 = v;
    g_415d82 = 0xFF;
    g_415d60 = v;
    g_415d83 = 0xFF;
    g_415d68 = v;
    g_415d84 = 0xFF;
    g_415d70 = v;
    g_415d85 = 0xFF;
    g_415d78 = v;
    snd_resetSideCharaBanks(0xFF);
}
