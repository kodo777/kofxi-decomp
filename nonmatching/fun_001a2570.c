/* NON-MATCHING best attempt: best 92.0%: pragma opt_returnloopdepthinstatementvalue on (84->85.4); delay/cnt fields volatile too + single-load int temps 'if ((c = p->cnt) < 0x18) p->cnt = c + 1; else if ((d = p->delay) < 4) p->delay = d + 1;' (85.4->88 with short temps, ->92 with int temps: removes dsll32/dsra32 and gives target lh/beqzl shape). Remaining: ours 800 vs 820 bytes - reset block emits only one of the cnt/delay zero stores (target sh zero,0xa + sh zero,8) and the final else lacks sh v0,6 (rep=cur) before delay=0, check whether CW merges the volatile stores; p in s8 not s4 (s-reg order of lo/hi/ret/e); slti v0 vs slti at for the <0xC1 tests; p->cur load not hoisted into the beql slot before lo|hi */
#include "symbols.h"

extern char g_9e9600[];
extern unsigned char g_9e9601[], g_9e9602[], g_9e9603[], g_9e9606[], g_9e9607[];
extern unsigned char g_9bea08[2][4];
extern int FUN_0011d378(int, int, unsigned char *);

typedef struct { volatile unsigned short cur, trig, prev, rep; volatile short delay, cnt; } Pad1a;

/* FUN_001a2570 0x1A2570, 832 bytes */
#pragma push
#pragma opt_returnloopdepthinstatementvalue on
int FUN_001a2570(int a0, int b0)
{
    int a = a0 & 0xFF, b = b0 & 0xFF;
    int ret = 1;
    unsigned short lo = 0, hi = 0;
    Pad1a *p = (Pad1a *)((char *)&g_9bea20 + a * 12);
    int o2 = b << 5, o1 = a << 7;
    unsigned char *e = (unsigned char *)g_9e9600 + o1 + o2;

    if (FUN_0011d378(a, b, e) == 0) {
        ret = 0;
    } else if (e[0] == 0) {
        if (g_9bea08[a][b] == 7) {
            unsigned short x;
            int t7 = g_9e9607[o1 + o2], t6;
            if (t7 < 0x30) x = 0x10;
            else if (t7 >= 0xC1) x = 0x40;
            else x = 0;
            t6 = g_9e9606[o1 + o2];
            if (t6 < 0x30) x |= 0x80;
            else if (t6 >= 0xC1) x |= 0x20;
            lo = g_9e9602[o1 + o2];
            if (lo == 0xFF) lo = (x & 0xFFFF) ^ 0xFF;
        } else {
            lo = g_9e9602[o1 + o2];
        }
        hi = g_9e9603[o1 + o2] << 8;
    }
    if (g_9bea08[a][b] != (g_9e9601[o1 + o2] >> 4))
        ret = 0;
    p->prev = p->cur;
    p->cur = lo | hi;
    p->cur ^= 0xFFFF;
    p->trig = (p->prev ^ 0xFFFF) & p->cur;
    if (g_gameMode == 8 && g_9e95c0 == 9) {
        if (p->prev ^ p->cur) {
            p->cnt = 0;
            p->delay = 0;
            p->rep = p->cur;
        } else {
            int c, d;
            p->rep = 0;
            if ((c = p->cnt) < 0x18) p->cnt = c + 1;
            else if ((d = p->delay) < 4) p->delay = d + 1;
            else { p->rep = p->cur; p->delay = 0; }
        }
    } else {
        if ((p->prev ^ p->cur) & 0xF0) {
            p->cnt = 0;
            p->delay = 0;
            p->rep = p->cur;
        } else {
            int c, d;
            p->rep = 0;
            if ((c = p->cnt) < 0x18) p->cnt = c + 1;
            else if ((d = p->delay) < 4) p->delay = d + 1;
            else { p->rep = p->cur; p->delay = 0; }
        }
        p->rep &= 0xF0;
    }
    return ret;
}
#pragma pop
