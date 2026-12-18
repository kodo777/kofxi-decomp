#define g_padSlots g_padSlots_symbols_h
#include "symbols.h"
#undef g_padSlots

extern unsigned short *file_getGamePlayPack5Entry5(void);
extern unsigned short pad_toDirBitInput(unsigned short a);
extern unsigned char g_padSlots[]; /* 0x22E-byte records */

/* FUN_00167020 0x167020, 512 bytes */
int FUN_00167020(int a0, int a1, unsigned char a2)
{
    short tbl[16] = { 1, 32, 8, 128, 2, 64, 4, 16, 49, 41, 168, 138, 194, 70, 84, 21 };
    unsigned short mask;
    unsigned short *p;
    unsigned char *rec;
    unsigned short t;
    int idx;
    int i;
    int cost;
    int v;
    unsigned short n;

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
    n = p[0];
    if (n <= (unsigned char)a1) {
        return 0;
    }
    {
        {
            t = (unsigned int)p[(a1 & 0xff) + 1] >> 1;
            rec = g_padSlots + a0 * 0x22e;
            cost = ((unsigned short *)((char *)p + t * 2))[1] & 0x1f;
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
