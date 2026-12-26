/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_415d40 g_415d40_shared_h
#include "symbols.h"
#undef g_415d40

extern int FUN_001284a8(char *fmt, ...);
extern void snd_startAfsRead(unsigned short file, void *buf);
extern int snd_pollAfsRead(unsigned short file, void *buf);
extern char s_3dce00[], s_3dce20[], s_3dce38[];
extern int g_415d08;
extern unsigned char g_415d20;
extern unsigned char g_415d40[];
extern unsigned short g_35e180[];
extern int g_392090[];
extern unsigned char g_47b2c0[][0x46000];

/* FUN_0014b8a0 0x14B8A0, 464 bytes */
/* desc: Voice bank load for slot b, a step per call (g_415d20): 1 frees the old bank and starts the AFS read of bank a (0..47) unless it
 * is loaded or has no file, 2 polls the read. */
void FUN_0014b8a0(unsigned short a, unsigned char b)
{
    a = (a & 0xFFFF) & 0x3F;
    if (a >= 48) {
        FUN_001284a8(s_3dce00, a);
        a = 0x30;
    }
    switch (g_415d20) {
    case 0:
        return;
    case 1:
        if ((g_35e180[a] == 0xFFFF) || (g_415d40[b] == a)) {
            g_415d20 = 0;
            break;
        }
        FUN_001b04a0(g_415d08);
        g_415d08 = 0;
        snd_startAfsRead(g_35e180[a], g_47b2c0[b]);
        FUN_001284a8(s_3dce20, b, a, g_392090[a]);
        g_415d40[b] = a;
        g_415d20++;
        break;
    case 2:
        if (snd_pollAfsRead(g_35e180[a], g_47b2c0[b])) {
            FUN_001284a8(s_3dce38);
            g_415d20 = 0;
        }
        break;
    }
}
