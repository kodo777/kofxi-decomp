/* NON-MATCHING best attempt: best 91.9%: stack args struct (hdr[24]+t[1][3]) gives right frame/offset; remaining: v should be int not uchar (extra andi), if(g_9e9478==0) branch-likely shape, bnezl on first branch */
#include "symbols.h"

extern void FUN_0019f6f0(void *);
extern void FUN_0019f700(void *);
extern void FUN_0019f6e0(int, void *);
extern int FUN_001a3420(int, int, int);

/* FUN_001745f0 0x1745F0, 352 bytes */
int FUN_001745f0(int slot)
{
    struct { unsigned char hdr[24]; unsigned char t[1][3]; } s60;
    unsigned char sp30[48];
#define sp60 s60.hdr
    unsigned int i;
    unsigned char v;

    FUN_0019f6f0(sp60);
    FUN_0019f700(sp30);
    i = slot & 0xff;
    if (sp60[1] == 0) {
        FUN_0019f6e0(0, s60.t[i]);
    } else {
        FUN_0019f6e0(i, s60.t[i]);
    }
    if (!(g_9bdad8 & (1 << (unsigned char)slot)) && !(g_9bda58[i] & 3)
        && ((v = g_9bdab8[i]) == 0 || v == 2 || g_sceneId == 0x303)) {
        if (g_gameMode == 0xE) {
            return FUN_001a3420(g_9e9480, 0, 8) != 0;
        }
        if (g_9e9478 == 0) {
            if (FUN_001a3420((unsigned char)slot, 0, 8) != 0) {
                return 5;
            }
        }
    }
    return 0;
}
