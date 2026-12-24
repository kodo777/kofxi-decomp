/* NON-MATCHING best attempt: best 94.3% (888 vs 892 bytes), unchanged on the 2nd attempt: control flow, loads and stores match; only the colour order is left (target y=v1, x/hh=t0, x0/e=t1; ours e=v1, y=t0, x=t1), and the missing mfc1/nop at 0xec is thought to follow from it. Same problem as 0x31a9d0: e (addu, n77, degree 60) is numbered after y=n62 and x=n61, all leave simplify in the 2nd scan, so e is coloured first; the target needs e numbered below x and y. Measured with explain only (differing words, seed = 109): e=0 then ((Unal *)e)->v=1 in the overflow block, with e=&((Ent *)g)[g_1da29e0++] and initialised x,y: 109, no change; saved index n with g[n].key stored first and e=&g[n] after: 113; e=&g[n] assigned twice: 113; px,py kept as float and converted at each use: 116; opt_propagation off without the volatile views: 143, e still a temporary, and the target's mul.s f1,f0,f13 is lost. Not measured: e=g; e+=g_1da29e0++ here. The current base form *(volatile unsigned int *)&w / &h stays best. Next: scripts/ubprobe.py on this form (human), whether the copy into e survives propagation through stack residue. */
#include "symbols.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

typedef struct {
    int a0;
    int a4;
    int a8;
    int ac;
    int x;
    int y;
    int hw;
    int hh;
    int a20;
    int a24;
    int a28;
    unsigned int w;
    unsigned int h;
    float fx;
    float fy;
    int rot;
    int a40;
    char pad44[0x110 - 0x44];
    unsigned int key;
    void (*fn)(void *);
} Ent31a;

typedef struct {
    char pad[0x18];
    unsigned char type;
    char pad19[3];
    unsigned short w;
    unsigned short h;
} Tex31a;

extern void FUN_00314e40(void *);
extern void FUN_00315700(void *);
extern void FUN_00316370(void *);
extern void FUN_00316bb0(void *);
extern void FUN_003177c0(void *);
extern void FUN_00318350(void *);
extern void FUN_00319010(void *);

/* FUN_0031ad50 0x31AD50, 896 bytes */
void FUN_0031ad50(int a0, float depth, float fx, float fy, int a1, int a2, int a3,
                  int cx, int cy, int c, int d, int e28, int w, int h,
                  unsigned short angle, int a40)
{
    Ent31a *e;
    Tex31a *t;
    int hw = *(volatile unsigned int *)&w * fx / 2.0f;
    int hh = *(volatile unsigned int *)&h * fy / 2.0f;
    int x, y;
    int x0, x1, y0, y1;

    x = (float)cx + hw;
    y = (float)cy + hh;
    y0 = y - hh;
    y1 = y + hh;
    x0 = x - hw;
    x1 = x + hw;
    if (x0 > 640 || x1 < 0) return;
    if (y0 > 480 || y1 < 0) return;
    if (g_1da29e0 >= 400) {
        ((Unal *)0)->v = 1;
    }
    e = (Ent31a *)((char *)g_1da4df0 + (g_1da29e0++ * 7) * 0x28);
    e->key = (unsigned int)(1000.0f * depth) + 0x80000000;
    e->a0 = a0;
    e->a4 = 0;
    e->x = x;
    e->y = y;
    e->hw = (unsigned int)w >> 1;
    e->hh = (unsigned int)h >> 1;
    e->a20 = c;
    e->a24 = d;
    e->a28 = e28;
    e->w = w;
    e->h = h;
    e->a8 = a2;
    e->ac = a3;
    e->fx = fx;
    e->fy = fy;
    e->rot = angle * 360u / 36000;
    e->a40 = a40;
    e->fn = FUN_00314e40;
    if (angle != 0) {
        e->fn = FUN_00315700;
    }
    t = (Tex31a *)a0;
    if (t->w > 256 || t->h > 256) {
        e->fn = FUN_00316bb0;
        if (t->w == 0x400 && t->type != 2) {
            e->fn = FUN_003177c0;
            if (g_sceneId == 0x303 || g_sceneId == 0x102) {
                e->fn = FUN_00318350;
            }
        }
        if (*(volatile unsigned short *)&angle != 0) {
            e->fn = FUN_00319010;
        }
    }
    if ((*(int *)&t->type & 0xff00) == 0x700) {
        if (t->w > 256 || t->h > 256) {
            ((Unal *)0)->v = 1;
        }
        e->a4 = g_1da4380[a1];
        e->fn = FUN_00316370;
    }
}
