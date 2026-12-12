/* NON-MATCHING best attempt: best 95.5%: a1 now unsigned char param and 'if (p[0] <= a1) return 0' gives slt at (was slt v1) with target operand order; left: c/n colouring swapped (target c=v1,n=a0; ours c=a0,n=v1), which shifts the post-colouring schedule (andi s0 mask and p[c+1] addu placed first in block) and addu p,t operand order of (p+1)[t]. Rule part broken: post-colouring pass (anti-dependences from register reuse), not source order/height; source tweaks don't reach it. Tried: (p+1)[t] (no change), int mask + u16 casts (94.9, addiu 0xff not daddiu: mask is u16), a1 >= p[0] (slt v1 again), positive if (p[0] > a1) around body (worse, block layout). Next: permuter on the c/n colouring. */
#define g_padSlots g_padSlots_symbols_h
#include "symbols.h"
#undef g_padSlots

extern unsigned short *file_getGamePlayPack5Entry5(void);
extern unsigned short pad_toDirBitInput(unsigned short a);
extern unsigned char g_padSlots[]; /* 0x22E-byte records */

/* FUN_00167020 0x167020, 512 bytes */
int FUN_00167020(int a0, unsigned char a1, unsigned char a2)
{
    short tbl[16] = { 0, 1, 2, 0, 4, 0x10, 0x40, 0, 8, 0x20, 0x80, 0, 0, 0, 0, 0 };
    unsigned short mask;
    unsigned short *p;
    unsigned char *rec;
    unsigned short t;
    int idx;
    int i;
    int cost;
    int v;

    if (a2 == 0) {
        return 1;
    }
    if (a2 == 1) {
        mask = 0;
    } else if (a2 < 18) {
        mask = ((unsigned short *)tbl)[a2 - 2];
    } else if (a2 == 18) {
        mask = 0xff;
    } else {
        mask = ~((unsigned short *)tbl)[a2 - 19] & 0xff;
    }
    p = file_getGamePlayPack5Entry5();
    if (p == 0) {
        return 0;
    }
    if (p[0] <= a1) {
        return 0;
    }
    {
        {
            t = (unsigned int)p[a1 + 1] >> 1;
            rec = g_padSlots + a0 * 0x22e;
            cost = (p + 1)[t] & 0x1f;
            mask = mask & 0xffff;
            for (i = 0; i < 64; i++) {
                if (i != 0) {
                    cost -= *(unsigned short *)(rec + idx * 4 + 0x1c);
                    if (cost < 0) {
                        return 0;
                    }
                }
                idx = (*(unsigned short *)(rec + 0x1a) - i + 64) % 64;
                v = (unsigned char)pad_toDirBitInput(*(unsigned short *)(rec + idx * 4 + 0x1e));
                if (mask == 0 && (unsigned short)v == mask) {
                    return 1;
                }
                if ((unsigned short)v & mask) {
                    return 1;
                }
                if ((unsigned short)v != 0) {
                    return 0;
                }
            }
        }
    }
    return 0;
}
