/* NON-MATCHING best attempt: best 95.4%: same diffs (p[0]/a1 compare in v1 not at; andi s0 mask and p[t+1] addu order). Tried this round: positive if (u8)a1 < p[0] around body (worse), p[0] <= (u8)a1 (93.3, gets at but swaps operands and s-regs), p[0] in a local n with !(c < n) (no change), t before rec (no change), pragma opt_propagation off (88.5), opt_common_subs off (85.3). Likely permuter/register-allocation */
#define g_padSlots g_padSlots_symbols_h
#include "symbols.h"
#undef g_padSlots

extern unsigned short *file_getGamePlayPack5Entry5(void);
extern unsigned short pad_toDirBitInput(unsigned short a);
extern unsigned char g_padSlots[]; /* 0x22E-byte records */

/* FUN_00167020 0x167020, 512 bytes */
int FUN_00167020(int a0, int a1, unsigned char a2)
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
    {
        unsigned short n = p[0];
        if (!((unsigned char)a1 < n)) {
            return 0;
        }
    }
    {
        {
            t = (unsigned int)p[(unsigned char)a1 + 1] >> 1;
            rec = g_padSlots + a0 * 0x22e;
            mask = mask & 0xffff;
            cost = p[t + 1] & 0x1f;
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
