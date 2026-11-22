/* NON-MATCHING best attempt: best 93.0%: (was 90.6%) alpha is int (li s0,255 addiu, passed unmasked) and c/d are unsigned short locals assigned chained 'c = s->w = w >> 16' with int-param prototypes for FUN_0032dee0/FUN_00206b30/FUN_002067b0 (gives target's andi 0xff then andi 0xffff at c*8 and before the calls); FUN_00206b30 x/y params int (target sign-extends). Remaining: register allocation only - pre-loop x/y webs in s1/s0 (ours a1/a0 until 0x600 adjust; 0x600/0x604 blocks want beqzl+lwc1 delay slot), target spills c to sq 0xc0 and keeps d in s7, fl s5 (ours s0), px/py s1/s2 (ours s3/s5), s = o->spr in s3 (ours s2), i++ is daddiu (ours addiu: try a 64-bit/other-typed counter), pal/res stack slots 0x100/0x110 swapped. Tried this pass: ushort params (worse), uchar c/d with (unsigned short) casts (93.0%, wrong masks) */
#include "symbols.h"
#include "menuctx.h"

typedef struct Ramp {
    unsigned char b0;
    unsigned char mode;
    unsigned char lo;
    unsigned char hi;
    unsigned char val;
    unsigned char b5;
    short s6;
    short s8;
    short sA;
    short sC;
    short sE;
} Ramp;

typedef struct MenuSpr {
    char pad0[8];
    unsigned short frame;    /* 0x08 */
    char padA[2];
    short ox;                /* 0x0C */
    short oy;                /* 0x0E */
    unsigned char on;        /* 0x10 */
    unsigned char vis;       /* 0x11 */
    unsigned char mode;      /* 0x12 */
    unsigned char pal;       /* 0x13 */
    unsigned char b14;       /* 0x14 */
    unsigned char flip;      /* 0x15 */
    unsigned char w;         /* 0x16 */
    unsigned char h;         /* 0x17 */
    Ramp ramp;               /* 0x18 */
} MenuSpr;

typedef struct MenuObj {
    short x;                 /* 0x00 */
    short y;                 /* 0x02 */
    float f4;                /* 0x04 */
    unsigned char f8;        /* 0x08 */
    char pad9[0x30 - 0x9];
    unsigned char f30;       /* 0x30 */
    unsigned char f31;       /* 0x31 */
    char pad32[0x40 - 0x32];
    int dx;                  /* 0x40 */
    int dy;                  /* 0x44 */
    char pad48[0x8c - 0x48];
    unsigned char f8c;       /* 0x8C */
    char pad8d[0x90 - 0x8d];
    float sx;                /* 0x90 */
    float sy;                /* 0x94 */
    char pad98[0xdc - 0x98];
    unsigned int fdc;        /* 0xDC */
    char pade0[0xea - 0xe0];
    unsigned short chr;      /* 0xEA */
    char padec[0x270 - 0xec];
    int f270;                /* 0x270 */
    char pad274[0x29a - 0x274];
    unsigned char f29a;      /* 0x29A */
    char pad29b;
    MenuSpr spr[3];          /* 0x29C */
    char pad314[0x600 - 0x314];
    int ex;                  /* 0x600 */
    int ey;                  /* 0x604 */
} MenuObj;

extern short *g_1c09bf0;
extern unsigned char D_3998A0[];
extern short D_9BF240[][512];

extern void FUN_0012eef0(MenuObj *o);
extern float FUN_0012fb50(float x, unsigned int a, unsigned char b);
extern unsigned int *FUN_0018d780(unsigned short a);
extern int *charRes_get(unsigned short a);
extern void FUN_0019f2c0(int a);
extern int FUN_00160790(Ramp *p);
extern void *FUN_00127120(void *d, const void *s, int n);
extern void FUN_0031e550(void);
extern void FUN_0032dc80(void *a, int b);
extern void FUN_0032dee0(int a, int b, void *c, int d);
extern void FUN_00206b30(int x, int y, int u, int v, int s, unsigned char fl);
extern void FUN_002067b0(int x, int y, int w, int h, int a, unsigned char flags);


/* FUN_00206df0 0x206DF0, 2256 bytes */
void FUN_00206df0(MenuObj *o)
{
    float sx = o->sx;
    float sy = o->sy;
    float scale = 1.0f;
    short x, y;
    short px, py;
    int i;
    MenuSpr *s;
    unsigned int *tbl;
    int off;
    char *p;
    unsigned int w;
    unsigned short c, d;
    unsigned short *pal;
    int alpha;
    unsigned char fl;
    int fx, fy;
    int res;

    if (g_menuCtx->f18) {
        scale = 0.5f;
    }
    if (g_1dde820 == 5) {
        x = g_1c09be0;
        y = g_1c09be4;
    } else {
        x = o->x;
        y = o->y;
    }
    if (o->f30 & 8) {
        if (o->f8c & 2) {
            x = x + o->dx * sx;
        } else {
            x = x - o->dx * sx;
        }
    }
    if (o->f31 & 8) {
        if (o->f8c & 1) {
            y = y + o->dy * sy;
        } else {
            y = y - o->dy * sy;
        }
    }
    if (o->f8c & 2) {
        x = x + o->ex * sx;
    } else {
        x = x - o->ex * sx;
    }
    if (o->f8c & 1) {
        y = y + o->ey * sy;
    } else {
        y = y - o->ey * sy;
    }
    FUN_0012eef0(o);
    s = o->spr;
    if (o->f270 & 4) {
        return;
    }
    FUN_0019f2c0(0x18000);
    o->f29a &= 0xfe;
    for (i = 0; i < 3; i++) {
        if ((o->fdc & 0x180000) && i != 0) {
            continue;
        }
        if (s->vis && s->on) {
            switch ((s->mode >> 4) & 0xf) {
            case 0:
                o->f4 = FUN_0012fb50(o->f4, o->fdc, o->f8);
                break;
            case 1:
                FUN_0012fb50(o->f4, o->fdc, 1);
                break;
            case 2:
                FUN_0012fb50(o->f4, o->fdc, 2);
                break;
            case 3:
                FUN_0012fb50(o->f4, o->fdc, 3);
                break;
            case 4:
                FUN_0012fb50(o->f4, o->fdc, 4);
                break;
            case 5:
                FUN_0012fb50(o->f4, o->fdc, 5);
                break;
            case 6:
                FUN_0012fb50(o->f4, o->fdc, 6);
                break;
            }
            tbl = FUN_0018d780(o->chr);
            if (tbl[0] <= s->frame) {
                s->frame = 0;
            }
            off = tbl[s->frame + 1];
            p = (char *)FUN_0018d780(o->chr) + off;
            w = *(unsigned int *)p;
            s->pal = w;
            s->b14 = w >> 8;
            c = s->w = w >> 16;
            d = s->h = w >> 24;
            if (g_1dde820 == 5) {
                FUN_00127120(g_menuCtx->f6E, g_1c09bf0 + (o->chr * 0xc00 + s->pal * 16), 32);
            } else if (g_menuCtx->f14) {
                FUN_001272d8(g_menuCtx->f6E, 0, 32);
                if (s->pal == g_menuCtx->tbl[g_menuCtx->f65 + g_menuCtx->f5C * 16]) {
                    g_menuCtx->f6E[g_menuCtx->f64 + 1] = 0xffff;
                }
            } else {
                FUN_00127120(g_menuCtx->f6E, &D_9BF240[D_3998A0[g_menuCtx->f0]][g_menuCtx->f20 * 256 + s->pal * 16], 32);
            }
            pal = g_menuCtx->f6E;
            if (s->ramp.b5 != 255) {
                alpha = s->ramp.b5;
            } else {
                alpha = s->ramp.val;
            }
            if (g_menuCtx->f30) {
                alpha = 255;
            }
            if (!(o->f270 & 0x49200) && !(o->f270 & 0x200000)) {
                FUN_00160790(&s->ramp);
            }
            fl = s->flip ^ o->f8c;
            fx = fl & 2;
            if (fx) {
                px = x - (short)(s->ox * sx);
            } else {
                px = x + (short)(s->ox * sx);
            }
            fy = fl & 1;
            if (fy) {
                py = y - (short)(s->oy * sy);
            } else {
                py = y + (short)(s->oy * sy);
            }
            res = *charRes_get(o->chr);
            if (fx) {
                px = px - sx * (c * 8);
            }
            if (fy) {
                py = py - sy * (d * 8);
            }
            FUN_0031e550();
            FUN_0032dc80(pal, 0);
            FUN_0032dee0(c, d, p + 4, res);
            if (g_1dde820 == 5) {
                FUN_00206b30(px, py, c, d, alpha, fl);
            } else {
                FUN_002067b0(g_1c09be0 + px * scale, g_1c09be4 + py * scale, c, d, alpha, fl);
            }
        }
        s++;
    }
}
