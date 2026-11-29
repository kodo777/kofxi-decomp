#include "symbols.h"

extern char s_3dce00[];
extern char s_3dce20[];
extern char s_3dce38[];
extern unsigned short g_35e180[];
extern int g_392090[];
extern char g_47b2c0[][0x46000];
extern void FUN_001284a8(char *, ...);
extern void file_loadAfsSync(unsigned short, void *);

/* snd_loadSideCharaBank 0x14B090, 256 bytes */
/* desc: Loads a character's per-side sound bank into the side's buffer if it is not already there. */
void snd_loadSideCharaBank(unsigned short a, unsigned char b)
{
    unsigned short j;
    unsigned char *p;
    unsigned short v;

    a = (unsigned short)a & 0x3f;
    if (a >= 48) {
        FUN_001284a8(s_3dce00, a);
        a = 48;
    }
    j = a;
    v = g_35e180[j];
    if (v != 0xffff) {
        p = &g_415d40 + b;
        if (*p != j) {
            file_loadAfsSync(v, g_47b2c0[b]);
            FUN_001284a8(s_3dce20, b, j, g_392090[j]);
            *p = a;
            FUN_001284a8(s_3dce38);
        }
    }
}
