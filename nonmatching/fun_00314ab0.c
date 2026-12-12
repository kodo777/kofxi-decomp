/* NON-MATCHING best attempt: best 93.8%: bounds test split into two chains 'if (x0 > 640 || xw < 0) return; if (y0 > 480 || yh < 0) return;' gives the target bgezl/b + bgez/b shape and equal length (92.4 -> 93.8; one nested if gave 91.0). t0-t3 vs a4-a7 lines are the same regs $8-$11 (ABI names). Left: g_1da29e0/e/sp block scheduling (ours loads g_1da29e0 before idx/sp, target after; bc1t vs bc1tl), sprite block slti a2/v1 vs at and bnel/beq vs bne/beql at s1c==1024. Tried: optsweep pragma opt_common_subs off = 86.4% (worse here); computing sp before e = 88.5% (with nested s1c==1024 if, unseparated). */
#include "symbols.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

typedef struct { unsigned short idx; short x; short y; short p6; float z; unsigned short c; unsigned short e; unsigned short w; unsigned short h; unsigned char b14; char p15[3]; float f18; float f1c; char p20[4]; int i24; char p28[12]; int i34; char p38[12]; float f44; float f48; char p4c[12]; int i58; } Src;
typedef struct { char pad0[0x18]; int a18; unsigned short s1c; unsigned short s1e; } Spr;
typedef struct { Spr *tbl; } Tbl;
typedef struct { int sp; int zero; int i8; int ic; int x0; int y0; int dx; int dy; int b; int c; int d; int w; int h; float f34; float f38; int i3c; char pad[0xd0]; int key; void (*fn)(void); } EntA;

extern void FUN_00314e40(void);
extern void FUN_00315700(void);
extern void FUN_00316370(void);
extern void FUN_00316bb0(void);
extern void FUN_003177c0(void);
extern void FUN_00318350(void);
extern void FUN_00319010(void);

/* FUN_00314ab0 0x314ab0, 752 bytes */
void FUN_00314ab0(float fx, float fy, float fz, char *t, Src *o)
{
    int x0, y0;
    int w, h;
    int x1, y1, xw, yh;
    EntA *e;
    Spr *sp;
    float f;

    x0 = (int)fx + o->x;
    y0 = (int)fy + o->y;
    w = o->w;
    h = o->h;
    x1 = x0 + (int)o->f44;
    y1 = y0 + (int)o->f48;
    xw = x0 + w;
    yh = y0 + h;
    if (x0 > 640 || xw < 0) return;
    if (y0 > 480 || yh < 0) return;
    if (g_1da29e0 >= 400) ((Unal *)0)->v = 1;
    e = (EntA *)&g_1da4df0[0] + g_1da29e0;
    sp = *(Spr **)(*(char **)t + o->idx * 12 + 8);
    g_1da29e0 = g_1da29e0 + 1;
    f = 1000.0f * (o->z + fz);
    e->key = (unsigned int)f + 0x80000000;
    e->sp = (int)sp;
    e->zero = 0;
    e->x0 = x1;
    e->y0 = y1;
    e->dx = x1 - x0;
    e->dy = y1 - y0;
    e->b = o->b14;
    e->c = o->c;
    e->d = o->e;
    e->w = w;
    e->h = h;
    e->i8 = o->i24;
    e->ic = o->i34;
    e->f34 = o->f18;
    e->f38 = o->f1c;
    e->i3c = o->i58;
    e->fn = FUN_00314e40;
    if (e->i3c != 0) e->fn = FUN_00315700;
    if (sp->s1c >= 257 || sp->s1e > 256) {
        e->fn = FUN_00316bb0;
        if (sp->s1c == 1024 && *(unsigned char *)&sp->a18 != 2) {
            e->fn = FUN_003177c0;
            if (g_sceneId == 0x303 || g_sceneId == 0x102) e->fn = FUN_00318350;
        }
        if (e->i3c != 0) e->fn = FUN_00319010;
    }
    if ((sp->a18 & 0xff00) == 0x700) {
        if (sp->s1c >= 257 || sp->s1e >= 257) ((Unal *)0)->v = 1;
        e->zero = g_1da4380[o->idx];
        e->fn = FUN_00316370;
    }
}

