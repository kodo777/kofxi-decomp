/* NON-MATCHING best attempt: best 99.8%: only diff is slti at,v0,14 / bnezl at (ours uses v0); tried nested vs early-return forms, u8 param, negated compare */
#include "symbols.h"

extern unsigned int g_9bd170;
extern unsigned char g_9bd078;
extern struct { char pad0[0xea]; unsigned short fea; unsigned short fec; char pad1[9]; unsigned char ff7; char pad2[0x398]; unsigned int f490; } *g_9bd188;
extern struct { char pad[0x8c]; unsigned char f8c; } *g_9bd148;
extern unsigned char FUN_00164b90(unsigned short, unsigned char, unsigned short);

/* FUN_00195ca0 0x195CA0, 208 bytes */
int FUN_00195ca0(int a0, unsigned char a1)
{
    if (g_9bd170 & 0xc00) {
        return -1;
    }
    if ((unsigned char)(a1 - 15) >= 14 && !(g_9bd078 & 4)) {
        if (!(g_9bd188->f490 & 0x2000)) {
            return 0;
        }
        if (!(g_9bd148->f8c & 0x80)) {
            if ((unsigned char)(FUN_00164b90(g_9bd188->fea, g_9bd188->ff7, g_9bd188->fec) & 0xf0) & 0x70) {
                return 0;
            }
        }
    }
    return -1;
}
