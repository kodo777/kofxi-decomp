/* NON-MATCHING best attempt: best 93.0%: only arg-setup order differs (target moves s2 into a0/a1 before the other args, ours delays the s2 move into the jal slot) in the FUN_00335bf0/FUN_00302ae0(base+900) calls; tried 2026-11-21: inlining x+136 instead of s2 (no CSE, s2 lost, worse) and char *s2 with (int) casts (same 93.0%); still untried: s2 as a struct pointer param or declared before x/y, callee prototypes taking pointer args, s2 as the switch's own local */
#include "symbols.h"

typedef struct { signed char t; signed char pad; short x; short y; } MEnt;
typedef struct { int pad[4]; MEnt *e; } Arg;
typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { unsigned short a, b, c; char r[6]; int w; } E16;
typedef struct { unsigned short a, b, c; char r[4]; unsigned short w; } E12;

extern void FUN_00330220(Arg *);
extern void FUN_00302ae0(char *, int, int);
extern void FUN_00302c50(char *, int, int, int);
extern void FUN_00302e00(char *, int, int, int, int);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
extern void FUN_00335d40(int, int, int);
extern void FUN_00335b20(int, int, int);
extern void FUN_00335bf0(int, int, int);
extern char g_3d2290[];
extern char g_3d22e4[];
extern Col g_3d22f0;
extern char g_3d22fc[];
extern unsigned char g_3d2630[];

/* FUN_003356c0 0x3356C0, 1120 bytes */
void FUN_003356c0(Arg *arg)
{
    MEnt *e;
    int x, y, i, m, k;
    char *s2;
    char *base;
    volatile Col *c;

    FUN_00330220(arg);
    e = arg->e;
    x = e->x;
    y = e->y;
    base = g_3d2290;
    switch (e->t) {
    case 0:
        m = g_1dde820;
        if (m == 9) {
            FUN_00302ae0(base, x, y);
            FUN_00302ae0(base + 24, x + 136, y);
        } else {
            k = m - 8;
            FUN_00302ae0(base + g_3d2630[k] * 12, x, y);
        }
        break;
    case 1: case 2: case 3: case 4: case 5: case 6:
    case 7: case 8: case 9: case 10:
        i = e->t - 1;
        if (i < 5) {
            FUN_00302ae0(base + 168, x, y);
            FUN_00302e00(base + 168, x + 32, y, 224, 64);
            FUN_00302ae0(base + 180, x + 256, y);
        } else {
            FUN_00302ae0(base + 156, x, y);
            FUN_00302e00(base + 168, x + 32, y, 224, 64);
            FUN_00302ae0(base + 168, x + 256, y);
        }
        s2 = (char *)(x + 136);
        FUN_00302ae0(base + (i + 65) * 12, (int)s2, y + 16);
        switch (g_1dde820) {
        case 8: {
            E16 *p = &((E16 *)g_92ee90)[i];
            FUN_00335d40(x, y, p->a);
            FUN_00335d40(x + 40, y, p->b);
            FUN_00335d40(x + 80, y, p->c);
            FUN_00335b20(x + 216, y + 16, (int)p->r);
            FUN_00335bf0((int)s2, y + 32, p->w);
            break;
        }
        case 10: {
            E16 *p = &((E16 *)g_92edf0)[i];
            FUN_00335d40(x, y, p->a);
            FUN_00335d40(x + 40, y, p->b);
            FUN_00335d40(x + 80, y, p->c);
            FUN_00335b20(x + 216, y + 16, (int)p->r);
            FUN_00335bf0((int)s2, y + 32, p->w);
            break;
        }
        case 9: {
            E12 *p = &((E12 *)g_92ecd0)[i];
            FUN_00335d40(x, y, p->a);
            FUN_00335d40(x + 40, y, p->b);
            FUN_00335d40(x + 80, y, p->c);
            FUN_00335b20(x + 216, y + 16, (int)p->r);
            FUN_00302ae0(base + 900, (int)s2, y + 34);
            FUN_00335bf0((int)s2, y + 32, p->w);
            break;
        }
        case 11: {
            E16 *p = &((E16 *)g_92ed50)[i];
            FUN_00335d40(x + 80, y, p->a);
            FUN_00335b20(x + 216, y + 16, (int)p->r);
            FUN_00335bf0((int)s2, y + 32, p->w);
            break;
        }
        case 12: {
            E12 *p = &((E12 *)g_92ec50)[i];
            FUN_00335d40(x + 80, y, p->a);
            FUN_00335b20(x + 216, y + 16, (int)p->r);
            FUN_00302ae0(base + 900, (int)s2, y + 34);
            FUN_00335bf0((int)s2, y + 32, p->w);
            break;
        }
        }
        break;
    case 11:
        FUN_00302ae0(base + 192, x, y);
        FUN_00302c50(g_3d22e4, x, y, -22487);
        c = (volatile Col *)&g_3d22f0;
        FUN_00302ea0(x + 32, y - 16, -22487, 64, 32, c->a, c->b, c->c, c->d, 255, 0, 3);
        FUN_00302c50(g_3d22fc, x + 96, y, -22487);
        break;
    }
}
