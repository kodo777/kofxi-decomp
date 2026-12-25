/* NON-MATCHING best attempt: best 99.5%: started with --rodata 0x3ef800 0x3ef81c (jtbl diff now only the @NN label name). Remaining site is label alignment: ours 'b L2; nop; nop(pad); L1: lbu s0,28; nop(pad); L2: lw v0,48(a0)', both labels 8-aligned (loop-block labels, weight >= 8); target L1 at fn+0x58c is not aligned and the b's slot copies L2's lw. Tried: switch with default first, and if (b5 != 255) alpha = b5; else alpha = val: same as the switch; if (alpha != 255) {} else, and goto over goto: bne fallthrough, 2236 bytes; inverted ternary: 99.1%. Next: a construct whose beq target is not a label block (weight < 8), or no_branch_likely / opt_repositioncode */
/* NON-MATCHING best attempt: best 99.5% (long i daddiu fixed): branch polarity/duplicated lw unchanged; goto/if/goto-label/assignment forms keep 99.5% or change size (2236/2252). */
/* NON-MATCHING best attempt: best 99.5% (2026-12-25, started with --rodata 0x3ef800 0x3ef81c; jtbl diff is only the @NN label name): remaining site is pure label alignment: ours b; nop; nop(pad); L1: lbu s0,28; nop(pad); L2: lw v0,48(a0) with L1 and L2 8-aligned (loop-weight labels); target L1 at fn+0x58c is NOT aligned and b's slot copies L2's lw. switch(default first), if(b5!=255) alpha=b5; else alpha=val: same as switch; if(alpha!=255){}else / goto-over-goto: bne fallthrough (2236 bytes); inverted ternary: 99.1%. Next: find why target L1 has weight < 8 (or no label), e.g. a construct whose then-block is not a label block; or no_branch_likely / opt_repositioncode. */
/* NON-MATCHING best attempt: best 99.5% (was 99.4%): declare long i (instead of int i) fixes the loop increment to target daddiu s6,s6,1 without andi masks (99.51, 2244/2244). Remaining: jtbl label vs @150, branch polarity of the ramp.b5==255 if (beq vs bne), missing duplicated lw v0,0x30(a0) in the b delay slot; local al/b5/val and branch/ternary variants do not change those. */
/* NON-MATCHING best attempt: best 99.4% (was 99.4%, now target size 2244): with split c/d assignments revert/reverse the alpha branch to 'if (s->ramp.b5 == 255) alpha=s->ramp.val; else alpha=s->ramp.b5;' so code size matches target 2244 bytes and most nops/moves align. Remaining: branch opcode polarity (target beq vs ours bne), missing duplicated 'lw v0,0x30(a0)' in the branch delay slot, and daddu/addiu on loop i. */
/* NON-MATCHING best attempt: best 98.5%: (was 97.4%) declare 's' before px/py (colorsolve hint: x->s1, s->s3, 97.7), 'short py, px' order (px s1/py s2, 97.9), wrap the loop in 'if (!(o->f270 & 4)) {...}' instead of early return (bnez to shared epilogue, 98.5), 'int res' declared before pal (fixes 0x100/0x110 slots). unsigned short i gave daddiu but adds andi masks (97.8, reverted). Remaining: w in a1 (target a2) with c/d split order (target: srl a1,w,16; andi v0,a1,0xff; sb a1; sq v0,0xc0; srl v0,w,24; andi s7 - try c=(u8)(w>>16) separate from s->w, or s->w = c after); alpha block delay slots (target lw v0,0x30(a0) of g_menuCtx->f30 hoisted into both arms of the b5!=255 if; we have nops); i++ is daddiu in target (int gives addiu; ushort adds masks: try long/u8 w/o masks); continue-target nop before daddiu; 8 bytes long overall */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_selectColorEffect FUN_0012eef0_shared_h
#define gfx_nextLayerDepth FUN_0012fb50_shared_h
#define actor_getCharSpriteTable FUN_0018d780_shared_h
#define FUN_0019f2c0 FUN_0019f2c0_shared_h
#define FUN_00206b30 FUN_00206b30_shared_h
#define gfx_resetDrawTextureCache FUN_0031e550_shared_h
#include "symbols.h"
#include "perm.h"
#undef actor_selectColorEffect
#undef gfx_nextLayerDepth
#undef actor_getCharSpriteTable
#undef FUN_0019f2c0
#undef FUN_00206b30
#undef gfx_resetDrawTextureCache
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

extern void actor_selectColorEffect(MenuObj *o);
extern float gfx_nextLayerDepth(float x, unsigned int a, unsigned char b);
extern unsigned int *actor_getCharSpriteTable(unsigned short a);
extern int *charRes_get(unsigned short a);
extern void FUN_0019f2c0(int a);
extern int gfx_stepAlphaRamp(Ramp *p);
extern void *FUN_00127120(void *d, const void *s, int n);
extern void gfx_resetDrawTextureCache(void);
extern void FUN_0032dc80(void *a, int b);
extern void FUN_0032dee0(int a, int b, void *c, int d);
extern void FUN_00206b30(int x, int y, int u, int v, int s, unsigned char fl);
extern void FUN_002067b0(int x, int y, int w, int h, int a, unsigned char flags);


/* FUN_00206df0 0x206DF0, 2256 bytes */
#pragma push
#pragma opt_rebuildconditionals off
void FUN_00206df0(MenuObj *o)
{
    float sx = o->sx;
    float sy = o->sy;
    float scale = 1.0f;
    short x, y;
    MenuSpr *s;
    short py, px;
    long i;
    unsigned int *tbl;
    int off;
    char *p;
    unsigned int w;
    unsigned short c, d;
    int res;
    unsigned short *pal;
    int alpha;
    unsigned char fl;
    int fx, fy;
    int bx, by;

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
        x += o->ex * sx;
    } else {
        x -= o->ex * sx;
    }
    if (o->f8c & 1) {
        y += o->ey * sy;
    } else {
        y -= o->ey * sy;
    }
    s = o->spr;
    actor_selectColorEffect(o);
    if (!(o->f270 & 4)) {
    FUN_0019f2c0(0x18000);
    bx = x;
    by = y;
    o->f29a &= 0xfe;
    for (i = 0; i < 3; i++) {
        if ((o->fdc & 0x180000) && i != 0) {
            continue;
        }
        if (s->vis && s->on) {
            switch ((s->mode >> 4) & 0xf) {
            case 0:
                o->f4 = gfx_nextLayerDepth(o->f4, o->fdc, o->f8);
                break;
            case 1:
                gfx_nextLayerDepth(o->f4, o->fdc, 1);
                break;
            case 2:
                gfx_nextLayerDepth(o->f4, o->fdc, 2);
                break;
            case 3:
                gfx_nextLayerDepth(o->f4, o->fdc, 3);
                break;
            case 4:
                gfx_nextLayerDepth(o->f4, o->fdc, 4);
                break;
            case 5:
                gfx_nextLayerDepth(o->f4, o->fdc, 5);
                break;
            case 6:
                gfx_nextLayerDepth(o->f4, o->fdc, 6);
                break;
            }
            tbl = actor_getCharSpriteTable(o->chr);
            if (tbl[0] <= s->frame) {
                s->frame = 0;
            }
            off = tbl[s->frame + 1];
            p = (char *)actor_getCharSpriteTable(o->chr) + off;
            w = *(unsigned int *)p;
            s->pal = w;
            s->b14 = w >> 8;
            c = (unsigned char)(w >> 16);
            s->w = c;
            d = (unsigned char)(w >> 24);
            s->h = d;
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
            /* PERM region: alpha block: the b after it has a nop where the target copies lw v0,0x30(a0) (+2 alignment nops) */
            PERM_RANDOMIZE(
            alpha = s->ramp.b5;
            switch (alpha) {
            case 255:
                alpha = s->ramp.val;
                break;
            }
            if (g_menuCtx->f30) {
                alpha = 255;
            }
            )
            if (!(o->f270 & 0x49200) && !(o->f270 & 0x200000)) {
                gfx_stepAlphaRamp(&s->ramp);
            }
            fl = s->flip ^ o->f8c;
            fx = fl & 2;
            if (fx) {
                px = bx - (short)(s->ox * sx);
            } else {
                px = bx + (short)(s->ox * sx);
            }
            fy = fl & 1;
            if (fy) {
                py = by - (short)(s->oy * sy);
            } else {
                py = by + (short)(s->oy * sy);
            }
            res = *charRes_get(o->chr);
            if (fx) {
                px = px - sx * (c * 8);
            }
            if (fy) {
                py = py - sy * (d * 8);
            }
            gfx_resetDrawTextureCache();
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
}
#pragma pop
