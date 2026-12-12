/* NON-MATCHING best attempt: best 92.7%: (91.4->92.7) sx/sy declared at function top as int, each assignment wrapped (short)(...) (x - (short)(e[0xc]*fx) etc., also the a240/a224 <<3 adjust): removes the v0->s6/s7 join copy and the extra ext before the call; now x/i/e regs differ less. Tried: short sx/sy at top (91.4, no change), ternary for sx/sy (92.2, join copy back). Left: sx/sy if/else branches use beqzl+lh hoist where target uses beqz+nop (target has a stray nop between then/else, 0x1742d4); call args: target computes sx-g_cam+0x18 into a2 then sign-extends after sd of p+4 (ordering of arg temps); sb 0x14 before srl 16 in w split (target srl a2 first); s5 = e[0x1d]==255 bne vs beql; early return bnez vs bnezl ld ra; jal selectColorEffect / sw s6 0x1b0 order. */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_selectColorEffect FUN_0012eef0_shared_h
#define gfx_nextLayerDepth FUN_0012fb50_shared_h
#define actor_getCharSpriteTable FUN_0018d780_shared_h
#define FUN_0019f2c0 FUN_0019f2c0_shared_h
#include "symbols.h"
#undef actor_selectColorEffect
#undef gfx_nextLayerDepth
#undef actor_getCharSpriteTable
#undef FUN_0019f2c0
#include "camera.h"

typedef struct Out {
    unsigned char *a;
    unsigned char *b;
    unsigned int h8;
    char pad0c[8];
    int w14;
    int w18;
    char pad1c[12];
    float f28;
    float f2c;
    unsigned char b30;
    unsigned char pad31;
    short x;
    short y;
    unsigned char b36;
    unsigned char pad37;
    float f38;
} Out;

extern int *actor_getCharSpriteTable(unsigned short a);
extern int *charRes_get(unsigned short a);
extern float gfx_nextLayerDepth(int fl, float f, int sel);
extern int FUN_0012efd0(unsigned char *o, unsigned char *e, int a, int b);
extern void actor_selectColorEffect(unsigned char *o);
extern void FUN_0019f2c0(int a);
extern void gfx_stepAlphaRamp(unsigned char *p);
extern void FUN_001a0560(void);
extern void gfx_queueSpriteWithOverlay(float a, float b, float c, short d, short e, int f, int g, int h, int i, int j, int k, char *l, Out *m, int n, int o, int p, int q);

/* FUN_00173c20 0x173C20, 2512 bytes */
void FUN_00173c20(unsigned char *o)
{
    float fsel;
    float fx = *(float *)(o + 0x90);
    short x = *(short *)o;
    float fy = *(float *)(o + 0x94);
    short y = *(short *)(o + 2);
    int sx, sy;
    unsigned char *s6;
    unsigned char *e;
    long i;
    Out out;
    unsigned char buf[0x70];

    if (o[0x30] & 8) {
        if (o[0x8c] & 2)
            x = x + *(int *)(o + 0x40) * fx;
        else
            x = x - *(int *)(o + 0x40) * fx;
    }
    if (o[0x31] & 8) {
        if (o[0x8c] & 1)
            y = y + *(int *)(o + 0x44) * fy;
        else
            y = y - *(int *)(o + 0x44) * fy;
    }
    if (o[0x8c] & 2)
        x += *(int *)(o + 0x600) * fx;
    else
        x -= *(int *)(o + 0x600) * fx;
    if (o[0x8c] & 1)
        y += *(int *)(o + 0x604) * fy;
    else
        y -= *(int *)(o + 0x604) * fy;

    s6 = o + 0x9c;
    e = o + 0x29c;
    out.a = s6;
    out.b = buf;
    out.f28 = fx;
    out.f2c = fy;
    actor_selectColorEffect(o);
    if (*(int *)(o + 0x270) & 4)
        return;
    FUN_0019f2c0(0x18000);
    {
        o[0x29a] &= 0xfe;
        for (i = 0; i < 3; i++) {
            unsigned short mode;
            int s7;
            char *p;
            int *tbl;
            int idx;
            int r316;
            unsigned short a240, a224;
            int s5;
            int i288;
            unsigned int w;
            int cr;
            if ((*(int *)(o + 0xdc) & 0x180000) && i)
                continue;
            if (e[0x11] && e[0x10]) {
                mode = e[0x12] & 3;
                switch ((e[0x12] >> 4) & 0xf) {
                case 0: fsel = *(float *)(o + 4) = gfx_nextLayerDepth(*(int *)(o + 0xdc), *(float *)(o + 4), o[8]); break;
                case 1: fsel = gfx_nextLayerDepth(*(int *)(o + 0xdc), *(float *)(o + 4), 1); break;
                case 2: fsel = gfx_nextLayerDepth(*(int *)(o + 0xdc), *(float *)(o + 4), 2); break;
                case 3: fsel = gfx_nextLayerDepth(*(int *)(o + 0xdc), *(float *)(o + 4), 3); break;
                case 4: fsel = gfx_nextLayerDepth(*(int *)(o + 0xdc), *(float *)(o + 4), 4); break;
                case 5: fsel = gfx_nextLayerDepth(*(int *)(o + 0xdc), *(float *)(o + 4), 5); break;
                case 6: fsel = gfx_nextLayerDepth(*(int *)(o + 0xdc), *(float *)(o + 4), 6); break;
                }
                switch (mode) {
                case 3:
                case 0:
                    switch (*(int *)(o + 0xdc) & ~0xff) {
                    case 0x100: case 0x200: case 0x80000: case 0x100000:
                        s7 = 0x2000;
                        break;
                    case 0x800: case 0x1000: case 0x2000: case 0x8000:
                    case 0x200000: case 0x400000: case 0x800000: case 0x1000000:
                    case 0x400: case 0x10000: case 0x20000: case 0x40000: case 0x4000:
                        s7 = 0;
                        break;
                    default:
                        FUN_001a0560();
                        break;
                    }
                    break;
                case 1:
                    s7 = 0;
                    break;
                case 2:
                    s7 = 0x2000;
                    break;
                }
                tbl = actor_getCharSpriteTable(*(unsigned short *)(o + 0xea));
                if ((unsigned int)*tbl <= *(unsigned short *)(e + 8))
                    *(unsigned short *)(e + 8) = 0;
                idx = tbl[*(unsigned short *)(e + 8) + 1];
                p = (char *)actor_getCharSpriteTable(*(unsigned short *)(o + 0xea)) + idx;
                *(int *)e = g_9b9e00;
                if (s6[0x3d]) {
                    out.w14 = 0;
                    out.w18 = -1;
                    if (*(int *)(o + 0xdc) & 0x80000)
                        out.w18 = *(int *)(*(int *)((char *)side_getMemberTask(*(int *)(o + 0xdc)) + 16) + (int)i * 0x28 + 0x29c);
                }
                w = *(unsigned int *)p;
                e[0x13] = w;
                e[0x14] = w >> 8;
                e[0x16] = w >> 16;
                e[0x17] = w >> 24;
                a240 = (unsigned char)(w >> 16);
                a224 = (unsigned char)(w >> 24);
                r316 = FUN_0012efd0(o, e, o[0x298], *(unsigned short *)(o + 0x292));
                i288 = *(int *)(s6 + 0x28);
                s5 = (unsigned char)e[0x1d];
                if (s5 == 255)
                    s5 = (unsigned char)e[0x1c];
                if (!(*(int *)(o + 0x270) & 0x49200) && !(*(int *)(o + 0x270) & 0x200000))
                    gfx_stepAlphaRamp(e + 0x18);
                if (*(int *)(o + 0xdc) & 0x70000) {
                    s5 = 255;
                    i288 = 0;
                }
                out.h8 = *(unsigned short *)(e + 8);
                out.b30 = e[0x15] ^ o[0x8c];
                if (out.b30 & 2)
                    sx = (short)(x - (short)(*(short *)(e + 0xc) * fx));
                else
                    sx = (short)(x + (short)(*(short *)(e + 0xc) * fx));
                if (out.b30 & 1)
                    sy = (short)(y - (short)(*(short *)(e + 0xe) * fy));
                else
                    sy = (short)(y + (short)(*(short *)(e + 0xe) * fy));
                out.b36 = 1;
                out.x = *(short *)o;
                out.y = *(short *)(o + 2);
                out.f38 = gfx_nextLayerDepth(*(int *)(o + 0xdc), *(float *)(o + 4), 8);
                if (!(*(int *)(o + 0xdc) & 0x300))
                    out.b36 = 0;
                else if (*(int *)(o + 0x48c) & 0x8000)
                    out.b36 = 0;
                else if (o[0x4f0] & 0x80)
                    out.b36 = 0;
                else if (i)
                    out.b36 = 0;
                else if (!e[0x1c])
                    out.b36 = 0;
                else if (*(short *)(o + 2) != 672)
                    out.b36 = 0;
                else if (*(int *)(o + 0x498) & 0x100)
                    out.b36 = 0;
                cr = *charRes_get(*(unsigned short *)(o + 0xea));
                if (out.b30 & 2)
                    sx = (short)(sx - fx * (a240 << 3));
                if (out.b30 & 1)
                    sy = (short)(sy - fy * (a224 << 3));
                gfx_queueSpriteWithOverlay(fx, fy, fsel, (short)(sx - g_cam.viewLeft), (short)(sy - g_cam.viewTop), (unsigned char)e[0x14], a240, a224, out.b30, r316, cr, p + 4, &out, s7, s6[0x3d], s5, i288);
            }
            e += 0x28;
        }
    }
}
