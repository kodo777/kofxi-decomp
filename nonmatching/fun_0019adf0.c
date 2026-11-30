/* NON-MATCHING best attempt: best 89.9%: row is two functions (0x19adf0 init now 96.4%, 0x19aed0 script interpreter 89.2%, reached only as scene_change(FUN_0019aed0) pointer; split the row). Init: g_9bae00 = ((unsigned long long)(g_9bae00 & 0xffff7fff) << 33) >> 33; gives the target and-then-dsll32/dsrl32 1 order, only an extra dsll32/dsra32 0 sign-extend before the and remains (try a signed/int cast inside, or a long long typed global view); g = ((struct{unsigned a:31;}*)&g)->a & 0xffff7fff gives the dsll32/dsrl32 pair but before the and (88.7%). #pragma peephole off (optsweep hint) is much worse when built through check: init 63.2%, interpreter 68.7% (sign-extends everywhere), do not use. Interpreter untouched: CW folds (x>>1)<<1 on the script offset into and -2 (target keeps srl/sll); o->flags/ctrl compare-chain scheduling; x/y store order in cases 8/c; final bound-check operand order (slt a0,a3 vs a2,a0) */
#include "symbols.h"

typedef struct { short pad0, pad2; short v; } ScrTbl6;
typedef struct { unsigned short w; short a, b; unsigned char c, d; float f; } ScrEnt;
typedef struct {
    short x, y, x2, y2, x3, y3;
    int vx, vy, ax, ay;
    unsigned char mode;
    signed char state;
    short s1e, s20, s22, idx, sel;
    int n;
    float f;
    short s30, s32, s34, s36, s38, flags;
    ScrEnt e[1];
} ScrObj;
typedef struct { int pad[4]; ScrObj *o; int pad14; int pad18; int *tgt; } ScrArg;

extern unsigned char g_9bd508;
extern char *g_9bd510;
extern unsigned g_9bae00;
extern void gfx_queueMesTextDraw(float f, int a0, int a1, int a2);

void FUN_0019aed0(ScrArg *arg0);
typedef struct { unsigned a : 31; } Bf31;


/* FUN_0019adf0 0x19ADF0 */
void FUN_0019adf0(ScrArg *arg0)
{
    ScrObj *o = arg0->o;
    short t;
    o->n = 0;
    t = o->x;
    o->x2 = t;
    o->x3 = t;
    t = o->y;
    o->y2 = t;
    o->y3 = t;
    o->mode = 7;
    o->state = 0;
    o->f = 1.0f;
    o->s20 = 0;
    o->s1e = 2;
    o->s22 = 2;
    o->idx = 0;
    o->s30 = 24;
    o->flags = 0;
    o->vy = 0;
    o->vx = 0;
    o->ay = 0;
    o->ax = 0;
    o->s32 = 0;
    o->s34 = 0;
    o->s36 = 640;
    o->s38 = 480;
    if (((short *)g_9bd50c)[2] != 24) {
        o->s1e >>= 1;
        o->s22 >>= 1;
    }
    g_9bae00 = ((unsigned long long)(g_9bae00 & 0xffff7fff) << 33) >> 33;
    scene_change((SceneFn)FUN_0019aed0, (int)arg0);
}

typedef struct { int p0, p4; unsigned char fl; char pad[3]; ScrTbl6 *tbl; char *scr; } ScrGlob;
#define g_9bd508 (g->fl)
#define g_9bae00 (*gf)

/* FUN_0019aed0 0x19AED0 */
void FUN_0019aed0(ScrArg *arg0)
{
    ScrObj *o = arg0->o;
    ScrGlob *g = (ScrGlob *)&g_9bd500;
#undef g_9bae00
    unsigned *gf = &g_9bae00;
#define g_9bae00 (*gf)
    char *base;
    unsigned short *scr;
    ScrEnt *e;
    int op, i, cnt, go, k, fl;
    unsigned off;
    ScrTbl6 *tbl;
    if (g_9bae00 & 0x8000) {
        o->s20 = 0;
        o->s1e = 0;
    }
    switch (o->state) {
    case 0:
        do {
            tbl = g->tbl;
            base = g->scr;
            off = ((unsigned *)base)[o->sel];
            off >>= 1;
            scr = (unsigned short *)base + off;
            e = &o->e[o->n];
            e->w = scr[o->idx];
            op = e->w & 0xf000;
            switch (op) {
            case 0:
                e->a = o->x;
                e->b = o->y;
                e->c = o->mode;
                e->d = g_9bd508;
                e->f = o->f;
                o->x = o->x + o->f * tbl[e->w].v;
                o->idx++;
                o->n++;
                o->s20 = o->s1e;
                if (o->s1e) {
                    g_9bd508 |= 1;
                    o->state = 1;
                }
                break;
            case 0x1000:
                g_9bd508 |= 1;
                o->state = 2;
                break;
            case 0x2000:
                o->x = o->x2;
                o->y = o->y + o->s30;
                o->idx++;
                fl = o->flags;
                if (fl & 3) {
                    i = o->idx;
                    cnt = 0;
                    go = 1;
                    do {
                        switch (scr[i] & 0xf000) {
                        case 0:
                            cnt++;
                            i++;
                            break;
                        case 0x2000:
                        case 0x1000:
                        case 0x3000:
                            go = 0;
                            break;
                        default:
                            i++;
                            break;
                        }
                    } while (go);
                    if (fl & 2) k = o->s30 / 2;
                    else k = o->s30;
                    o->x = o->s32 + o->s36 / 2 - ((unsigned short)cnt * (short)k) / 2;
                }
                break;
            case 0x3000:
                o->x = o->x2;
                o->y = o->y2;
                o->n = 0;
                o->idx++;
                break;
            case 0x4000:
                o->mode = e->w;
                o->idx++;
                break;
            case 0x5000:
                o->s1e = e->w & 0xfff;
                o->idx++;
                break;
            case 0x6000:
                o->s20 = e->w & 0xfff;
                o->idx++;
                g_9bd508 |= 1;
                o->state = 1;
                break;
            case 0x7000:
                g_9bd508 &= 0xfd;
                if (e->w & 1) g_9bd508 |= 2;
                o->idx++;
                break;
            case 0x8000:
                o->idx++;
                o->x2 = o->x = e->w & 0xfff;
                o->y2 = o->y = scr[o->idx++];
                break;
            case 0x9000:
                o->f = e->w & 0xf;
                o->idx++;
                break;
            case 0xa000:
                if (e->w & 1) o->mode = 7;
                if (e->w & 2) o->s1e = o->s22;
                if (e->w & 4) g_9bd508 &= 0xfd;
                if (e->d & 8) o->f = 1.0f;
                if (e->d & 0x10) {
                    o->x2 = o->x = o->x3;
                    o->y2 = o->y = o->y3;
                }
                o->idx++;
                break;
            case 0xb000:
                o->idx++;
                break;
            case 0xc000:
                o->s22 = o->s1e = e->w & 0xfff;
                o->idx++;
                break;
            case 0xd000:
                i = o->idx + 1;
                cnt = 0;
                go = 1;
                do {
                    switch (scr[i] & 0xf000) {
                    case 0:
                        cnt++;
                        i++;
                        break;
                    case 0x2000:
                    case 0x1000:
                    case 0x3000:
                        go = 0;
                        break;
                    default:
                        i++;
                        break;
                    }
                } while (go);
                if (e->w & 1) {
                    k = o->s30 / 2;
                    o->flags |= 2;
                } else {
                    k = o->s30;
                    o->flags |= 1;
                }
                o->x = o->s32 + o->s36 / 2 - ((unsigned short)cnt * (short)k) / 2;
                o->idx++;
                break;
            case 0xe000:
                g_9bae00 |= 0x10000;
                o->idx++;
                break;
            }
        } while (!(g_9bd508 & 1));
        break;
    case 1:
        o->s20--;
        if (o->s20 <= 0) {
            o->state = 0;
            g_9bd508 &= 0xfe;
        }
        break;
    case 2:
        if (arg0->tgt) {
            *(int *)(arg0->tgt[4] + 0xb8) |= 2;
            o->state = 3;
        }
        g_9bae00 |= 0x80000000;
        break;
    case 3:
        break;
    }
    gfx_queueMesTextDraw(g_9bd580, *(int *)(g_9bd530 + 8), o->n, (int)arg0);
    go = 0;
    if (o->vx) {
        if (o->vx > 0) {
            if (o->s32 + o->s36 + o->s30 < o->x + (o->vx >> 16)) go = 1;
        } else {
            if (o->x + (o->vx >> 16) < o->s32 - o->s30) go = 1;
        }
    }
    if (o->vy) {
        if (o->vy > 0) {
            if (o->s34 + o->s38 < o->y + (o->vy >> 16)) go = 1;
        } else {
            if (o->y + (o->vy >> 16) < o->s34 - o->s30) go = 1;
        }
    }
    if (go) task_destroy(arg0);
    o->vx += o->ax;
    o->vy += o->ay;
}
