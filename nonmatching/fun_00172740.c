/* NON-MATCHING best attempt: best 94.2%: andi pad early + duplicated andi a1 in bnel delay still unreproduced; also tail p[5] and the lhu p[2]-before-out order differ. Retry (3 checks) tried: int return with pad=f()&0xffff in one statement (no change), flipped tail if(p[0x111]!=0) (gives bnezl but loses the b/sh v1 duplicate, worse), u16 return+u16 pad+u16 param to FUN_001a28b0 (worse: mask moves after lhu g_sceneId) */
#include "symbols.h"

extern unsigned short g_charTbl[];
extern unsigned short FUN_001a3420(int, int, int);
extern unsigned short FUN_001a28b0(int, int);
extern unsigned short FUN_0033b4f0(int, int);
extern void FUN_003440d0(unsigned short *);

/* FUN_00172740 0x172740, 720 bytes */
void FUN_00172740(int a)
{
    unsigned short out = 0;
    unsigned short *p;
    int pad;

    if ((g_gameMode != 14 || a == 0) && a < 2) {
    pad = FUN_001a3420(a, 1, 0);
    pad &= 0xFFFF;
    p = g_charTbl + a * 279;
    if (g_sceneId == 0x303) {
        if (g_gameMode == 14) {
            out = FUN_001a28b0(g_9e9480, (unsigned short)pad);
            out = FUN_0033b4f0(g_9e9480, out);
        } else {
            out = FUN_001a28b0(a & 0xFF, (unsigned short)pad);
            out = FUN_0033b4f0(a, out);
        }
    } else {
        if (pad & 0x10) out |= 1;
        if (pad & 0x40) out |= 2;
        if (pad & 0x80) out |= 4;
        if (pad & 0x20) out |= 8;
        if (pad & 0x4000) out |= 0x200;
        if (pad & 0x2000) out |= 0x800;
        if (pad & 0x8000) out |= 0x100;
        if (pad & 0x1000) out |= 0x400;
        if (pad & 0x800) out |= 0x1000;
        if (pad & 8) out |= 0x2000;
        if (pad & 0x200) out |= 0x4000;
        if (pad & 0x100) out |= 0x8000;
    }
    if (g_9e9478 & 0xFE000000) {
        if (g_9e9480 == a)
            FUN_003440d0(&out);
    } else {
        p[1] = p[2];
        p[2] = out;
        p[3] = p[2] & (p[1] ^ p[2]);
        p[4] = p[1] & (p[1] ^ p[2]);
        p[6] = 0;
        if ((p[3] | p[4]) != 0) {
            p[0x110] = 16;
            p[0x111] = 0;
        }
        if (p[0x111] == 0)
            p[5] = p[2];
        else
            p[5] = 0;
    }
    }
}
