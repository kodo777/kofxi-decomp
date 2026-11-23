/* NON-MATCHING best attempt: best 84.0%: Pad1a struct {volatile ushort cur,trig,prev,rep; short delay,cnt} at g_9bea20+a*12 (only ushort fields volatile: full volatile double-loads cnt++) gave 75->81.7; if(xor){reset}else{count} order; first chain 'else if(t7>=0xC1) x=0x40; else x=0' + 'x|=0x80' fixed andi/bnezl (84.0). Remaining: p lands in s2 not s4 (a/b in s4/s3 vs s3/s2), slti v0 vs slti at for <0xC1 tests, p->cur load not hoisted before lo|hi (target lhu a1,0(s4) in beql slot) */
#include "symbols.h"

extern char g_9e9600[];
extern unsigned char g_9e9601[], g_9e9602[], g_9e9603[], g_9e9606[], g_9e9607[];
extern unsigned char g_9bea08[2][4];
extern int FUN_0011d378(int, int, unsigned char *);

typedef struct { volatile unsigned short cur, trig, prev, rep; short delay, cnt; } Pad1a;

/* FUN_001a2570 0x1A2570, 832 bytes */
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
            p->rep = 0;
            if (p->cnt < 0x18) p->cnt++;
            else if (p->delay < 4) p->delay++;
            else { p->rep = p->cur; p->delay = 0; }
        }
    } else {
        if ((p->prev ^ p->cur) & 0xF0) {
            p->cnt = 0;
            p->delay = 0;
            p->rep = p->cur;
        } else {
            p->rep = 0;
            if (p->cnt < 0x18) p->cnt++;
            else if (p->delay < 4) p->delay++;
            else { p->rep = p->cur; p->delay = 0; }
        }
        p->rep &= 0xF0;
    }
    return ret;
}
