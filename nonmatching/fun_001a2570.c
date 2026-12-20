/* NON-MATCHING best attempt: no new gain: 6 declaration orders of s3/s4/s1 and alternate s1 types keep 95.2% (820/820). */
/* NON-MATCHING best attempt: best 95.2%: slti fixed: 't6 > 0xC0' (was >= 0xC1) gives slti at like target; only remaining diff is a=s4/p=s3 swap (target a=s3,p=s4,b=s2) + resulting prologue schedule. Tried 2026-12-12: decl order a,b before p (no change); p=&((Pad1a*)&g_9bea20)[a] after a= (no change); p as macro (no CSE, 77.9%); unsigned char params (a=s3 but p=s2, b re-andi'd, 91.4%); unsigned char locals from int params (90.6%). Likely stack-residue swap (residue probe up to 97.8%); permuter candidate (register-only). */
#include "symbols.h"

extern char g_9e9600[];
extern unsigned char g_9e9601[], g_9e9602[], g_9e9603[], g_9e9606[], g_9e9607[];
extern unsigned char g_9bea08[2][4];
extern int FUN_0011d378(int, int, unsigned char *);

typedef struct { volatile unsigned short cur, trig, prev, rep; volatile short delay, cnt; } Pad1a;

/* FUN_001a2570 0x1A2570, 832 bytes */
#pragma push
#pragma opt_returnloopdepthinstatementvalue on
#pragma optimization_level 3
int FUN_001a2570(int a0, int b0)
{
    int a, b;
    Pad1a *p;
    int ret = 1;
    unsigned short lo = 0, hi = 0;
    int o2, o1;
    unsigned char *e;
    a = a0 & 0xFF;
    p = &((Pad1a *)&g_9bea20)[a];
    b = b0 & 0xFF;
    o2 = b << 5; o1 = a << 7;
    e = (unsigned char *)g_9e9600 + o1 + o2;

    if (FUN_0011d378(a, b, e) == 0) {
        ret = 0;
    } else if (e[0] == 0) {
        if (g_9bea08[a][b] == 7) {
            unsigned short x;
            int t7 = g_9e9607[o1 + o2], t6;
            if (t7 < 0x30) x = 0x10;
            else if (t7 > 0xC0) x = 0x40;
            else x = 0;
            t6 = g_9e9606[o1 + o2];
            if (t6 < 0x30) x |= 0x80;
            else if (t6 > 0xC0) x |= 0x20;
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

