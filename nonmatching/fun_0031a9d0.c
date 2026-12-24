/* NON-MATCHING best attempt: best 95.7% (older saved form); a cleaner form scores 94.3% with control flow, loads and stores right and only colour order left (missing mfc1/nop at 0xec and beql at 0x2b0 remain, thought to follow from it, not verified). Cleaner form = src/fun_0031b0d0.c shape: int cx,cy; int hw=*(volatile unsigned int *)&w*fx/2.0f; hh same with h,fy; cx=(float)x+hw; cy=(float)y+hh; left,right,top,bottom; unsigned short angle, *(volatile unsigned short *)&angle in the last test only. Measured (explain/colorsolve, K=25): e=n76 degree 59, cy=n61, cx=n60 all leave simplify in the 2nd scan, coloured highest number first (e,cy,cx); target needs cy,cx,e so e must be numbered below cx. Nodes are numbered at the defining instruction, so e (addu) always comes after the mfc1 of cx/cy. No effect on that order (explain only): static inline allocator returning e, e=0 at top, (Ent *)(int) cast on e, e=0 with opt_lifetimes+opt_dead_assignments off. Worse: e=g_1da4df0 at top then e+=idx, ((Ent *)g_1da4df0)[i].f everywhere, opt_propagation off. Untested idea: the copy into e not propagated (stack residue, bit 3); unit has no row in build/ubprobe/report.tsv, a human should run scripts/ubprobe.py on the 94.3% form of this and 0x31ad50 (same e/cy/cx order) */
#include "symbols.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal31a;
#pragma pack()

typedef struct {
    char pad[0x18];
    int flags;
    unsigned short w1c, w1e;
} Obj31a;

typedef struct {
    Obj31a *p;
    int pal;
    int c, d;
    int x, y;
    int hw, hh;
    int col, a24, a28;
    unsigned int w, h;
    float fx, fy;
    int rot;
    char pad[0x110 - 0x40];
    unsigned key;
    void (*fn)(void);
} Ent31a;

extern void FUN_00314e40(void);
extern void FUN_00315700(void);
extern void FUN_00316370(void);
extern void FUN_00316bb0(void);
extern void FUN_003177c0(void);
extern void FUN_00318350(void);
extern void FUN_00319010(void);

/* FUN_0031a9d0 0x31A9D0, 896 bytes */
void FUN_0031a9d0(Obj31a *p, int b, int c, int d, int x, int y, int col, int a24,
                  int a28, unsigned int w, unsigned int h, unsigned short angle,
                  float depth, float fx, float fy)
{
    Ent31a *e;
    int hw, hh, cy;
    int top, bottom, left, right;

    hw = (int)((float)w * fx / 2.0f);
    hh = (int)((float)h * fy / 2.0f);
    cy = (float)y + (float)hh;
    top = cy - hh;
    bottom = cy + hh;
    x = (float)x + (float)hw;
    left = x - hw;
    right = x + hw;
    if (left > 640 || right < 0) {
        return;
    }
    if (top > 480 || bottom < 0) {
        return;
    }
    if (g_1da29e0 >= 400) {
        ((Unal31a *)0)->v = 1;
    }
    e = (Ent31a *)((char *)g_1da4df0 + (g_1da29e0++ * 7) * 0x28);
    e->key = (unsigned)(1000.0f * depth) + 0x80000000;
    e->p = p;
    e->pal = 0;
    e->x = x;
    e->y = cy;
    e->hw = w >> 1;
    e->hh = h >> 1;
    e->col = col;
    e->a24 = a24;
    e->a28 = a28;
    e->w = w;
    e->h = h;
    e->c = c;
    e->d = d;
    e->fx = fx;
    e->fy = fy;
    e->rot = angle * 360 / 36000u;
    e->fn = FUN_00314e40;
    if (angle != 0) {
        e->fn = FUN_00315700;
    }
    if (p->w1c > 256 || p->w1e > 256) {
        e->fn = FUN_00316bb0;
        if (p->w1c == 0x400 && *(unsigned char *)&p->flags != 2) {
            e->fn = FUN_003177c0;
            if (g_sceneId == 0x303 || g_sceneId == 0x102) {
                e->fn = FUN_00318350;
            }
        }
        if (angle != 0) {
            e->fn = FUN_00319010;
        }
    }
    if ((p->flags & 0xff00) == 0x700) {
        if (p->w1c > 256 || p->w1e > 256) {
            ((Unal31a *)0)->v = 1;
        }
        e->pal = g_1da4380[b];
        e->fn = FUN_00316370;
    }
}
