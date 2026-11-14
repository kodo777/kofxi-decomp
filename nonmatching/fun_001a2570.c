/* NON-MATCHING best attempt: best 75.2%: per-field byte arrays (g_9e9601/02/03/06/07 as separate symbols, flat index a<<7+b<<5) fixed prologue/regs; remaining: x threshold chain (slti at in likely-branch delay slot vs ours slti v0), and p[2]=p[0] load/store scheduling (target reloads lhu a1,0(s4) twice). tried if-chain orders, int locals, ushort x */
#include "symbols.h"

extern char g_9e9600[];
extern unsigned char g_9e9601[], g_9e9602[], g_9e9603[], g_9e9606[], g_9e9607[];
extern unsigned char g_9bea08[2][4];
extern int FUN_0011d378(int, int, unsigned char *);

/* FUN_001a2570 0x1A2570, 832 bytes */
int FUN_001a2570(int a0, int b0)
{
    int a = a0 & 0xFF, b = b0 & 0xFF;
    int ret = 1;
    unsigned short lo = 0, hi = 0;
    unsigned short *p = (unsigned short *)((char *)&g_9bea20 + a * 12);
    int o2 = b << 5, o1 = a << 7;
    unsigned char *e = (unsigned char *)g_9e9600 + o1 + o2;

    if (FUN_0011d378(a, b, e) == 0) {
        ret = 0;
    } else if (e[0] == 0) {
        if (g_9bea08[a][b] == 7) {
            unsigned short x;
            int t7 = g_9e9607[o1 + o2], t6;
            if (t7 < 0x30) x = 0x10;
            else if (t7 < 0xC1) x = 0;
            else x = 0x40;
            t6 = g_9e9606[o1 + o2];
            if (t6 < 0x30) x = (x | 0x80) & 0xFFFF;
            else if (t6 >= 0xC1) x = (x | 0x20) & 0xFFFF;
            lo = g_9e9602[o1 + o2];
            if (lo == 0xFF) lo = (x & 0xFFFF) ^ 0xFF;
        } else {
            lo = g_9e9602[o1 + o2];
        }
        hi = g_9e9603[o1 + o2] << 8;
    }
    if (g_9bea08[a][b] != (g_9e9601[o1 + o2] >> 4))
        ret = 0;
    p[2] = p[0];
    p[0] = lo | hi;
    p[0] ^= 0xFFFF;
    p[1] = (p[2] ^ 0xFFFF) & p[0];
    if (g_gameMode == 8 && g_9e95c0 == 9) {
        if ((p[2] ^ p[0]) == 0) {
            p[3] = 0;
            if (p[5] < 0x18) p[5]++;
            else if (p[4] < 4) p[4]++;
            else { p[3] = p[0]; p[4] = 0; }
        } else {
            p[5] = 0;
            p[4] = 0;
            p[3] = p[0];
        }
    } else {
        if (((p[2] ^ p[0]) & 0xF0) == 0) {
            p[3] = 0;
            if (p[5] < 0x18) p[5]++;
            else if (p[4] < 4) p[4]++;
            else { p[3] = p[0]; p[4] = 0; }
        } else {
            p[5] = 0;
            p[4] = 0;
            p[3] = p[0];
        }
        p[3] &= 0xF0;
    }
    return ret;
}
