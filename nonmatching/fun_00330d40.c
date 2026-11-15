/* NON-MATCHING best attempt: best 96.6%: only register allocation differs (target s0=o,s1=y16,s2=inf,s3=k,s4=x,s5=y,s6=x32; ours permutes them). Tried: volatile Col* for colour args, x32/y16/x256 temps, local decl order, k declared late. */
#include "symbols.h"

typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { char b[12]; } Ent3;
typedef struct { signed char t; char pad; short x; short y; } Inf;
typedef struct { char pad[16]; Inf *inf; } Obj;

extern int FUN_001a3210(void);
extern void FUN_00330220(void *);
extern void FUN_00302ae0(void *, int, int);
extern void FUN_00302ba0(void *, int, int, int);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
extern char g_3d1980[], g_3d1998[], g_3d19a4[], g_3d19bc[], g_3d19ec[], g_3d1a04[], g_3d1968[];
extern Col g_3d198c, g_3d19b0, g_3d19f8;
extern Ent3 g_3d18f0[];
extern unsigned char g_3d1a38[], g_3d1a48[];
extern unsigned char g_3d1a50[][6];

void FUN_00330d40(Obj *o)
{
    Inf *p;
    int x256, y16, x32;
    int y, x;
    unsigned char k;
    volatile Col *c;
    k = FUN_001a3210() ? 11 : 9;
    FUN_00330220(o);
    p = o->inf;
    x = p->x;
    y = p->y;
    if (p->t < 3) {
        Ent3 *e;
        FUN_00302ba0(g_3d1980, x, y, 160);
        y16 = y - 16;
        x32 = x + 32;
        c = (volatile Col *)&g_3d198c;
        FUN_00302ea0(x32, y16, -22477, 208, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
        FUN_00302ba0(g_3d1998, x + 240, y, 160);
        FUN_00302ae0(&g_3d18f0[g_3d1a38[p->t]], x, y);
        e = &g_3d18f0[k];
        x256 = x + 256;
        FUN_00302ae0(e, x256, y);
        if (g_1dde800 < 3) {
            if (g_1dde800 == p->t) {
                if (g_1dde7f8 == 0) {
                    FUN_00302ae0(g_3d19ec, x, y);
                    c = (volatile Col *)&g_3d19f8;
                    FUN_00302ea0(x32, y16, -22477, 192, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
                    FUN_00302ae0(g_3d1a04, x + 224, y);
                    FUN_00302ae0(&g_3d18f0[g_3d1a38[p->t]], x, y);
                    FUN_00302ae0(e, x256, y);
                } else {
                    FUN_00302ae0(&g_3d18f0[g_3d1a48[p->t]], x, y);
                    FUN_00302ae0(g_3d1968, x256, y);
                }
            }
        }
    } else {
        if (p->t == g_3d1a50[g_1dde7f8][g_1dde800]) {
            FUN_00302ae0(g_3d19ec, x, y);
            c = (volatile Col *)&g_3d19f8;
            FUN_00302ea0(x + 32, y - 16, -22477, 192, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
            FUN_00302ae0(g_3d1a04, x + 224, y);
            FUN_00302ae0(&g_3d18f0[g_3d1a38[p->t]], x, y);
        } else {
            FUN_00302ba0(g_3d19a4, x, y, 160);
            c = (volatile Col *)&g_3d19b0;
            FUN_00302ea0(x + 32, y - 16, -22477, 192, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
            FUN_00302ba0(g_3d19bc, x + 224, y, 160);
            FUN_00302ae0(&g_3d18f0[g_3d1a38[p->t]], x, y);
        }
    }
}
