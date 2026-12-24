/* NON-MATCHING best attempt: best 99.9%: code words all match (objdiff prints 100.0%, 2508/2508 bytes), image NOT identical: only the jump table reference is left (jtbl_003DD5E0 vs our own @177), because the unit was started without --rodata. NEXT STEP: fn.py start 0x173c20 --rodata 0x3DD5E0 0x3DD5FC (7 entries, end from sltiu 7, not checked against the bytes), then fn.py check. What decided it (94.1->99.9): e is a pointer to a volatile struct (0x28-byte sprite layer): orders the byte stores, keeps the two lh out of the branch slots (beqz+nop, aligned else); a (volatile T *) cast at the access is ignored by CW, the declared pointer type must be volatile. Bytes 0x1c/0x1d are read through a non-volatile cast (beql + lbu in slot); sx/sy -= g_cam as statements before the call; out.a = s6 stored last (jal slot); hi = w >> 16 computed before the b14 store (srl order, a2) */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_selectColorEffect FUN_0012eef0_shared_h
#define gfx_nextLayerDepth FUN_0012fb50_shared_h
#define actor_getCharSpriteTable FUN_0018d780_shared_h
#define FUN_0019f2c0 FUN_0019f2c0_shared_h
#include "symbols.h"
#include "port.h"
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

typedef struct SpriteLayer {
    int w0;
    char pad04[4];
    unsigned short frame;
    char pad0a[2];
    short dx;
    short dy;
    unsigned char b10;
    unsigned char b11;
    unsigned char b12;
    unsigned char b13;
    unsigned char b14;
    unsigned char b15;
    unsigned char b16;
    unsigned char b17;
    unsigned char ramp[4];
    unsigned char b1c;
    unsigned char b1d;
    char pad1e[0x28 - 0x1e];
} SpriteLayer;

extern int *actor_getCharSpriteTable(unsigned short a);
extern int *charRes_get(unsigned short a);
/* CodeWarrior keeps the attempt's argument order (93.3%; the definition's order gives 93.0%): the same EE registers, but the
   port passes arguments on the i686 stack in order, so it calls in the definition's order (census decl-order). Temporary:
   docs/PORT.md 'Temporary port arrangements' */
PORT_DUAL_DECL("gfx_nextLayerDepth: attempt order (int, float, int) for CodeWarrior, the definition's (float, int, int) for the port")
#ifdef __MWERKS__
extern float gfx_nextLayerDepth(int fl, float f, int sel);
#define LAYER(fl, f, sel) gfx_nextLayerDepth(fl, f, sel)
#else
extern float gfx_nextLayerDepth(float f, int fl, int sel);
#define LAYER(fl, f, sel) gfx_nextLayerDepth(f, fl, sel)
#endif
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
    volatile SpriteLayer *e;
    int sy, sx;
    unsigned char *s6;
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
    e = (volatile SpriteLayer *)(o + 0x29c);
    out.b = buf;
    out.f28 = fx;
    out.f2c = fy;
    out.a = s6;
    actor_selectColorEffect(o);
    if (!(*(int *)(o + 0x270) & 4)) {
        FUN_0019f2c0(0x18000);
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
            unsigned int w, hi;
            int cr;
            if ((*(int *)(o + 0xdc) & 0x180000) && i)
                continue;
            if (e->b11 && e->b10) {
                int b12 = e->b12;
                mode = b12 & 3;
                switch ((b12 >> 4) & 0xf) {
                case 0: fsel = *(float *)(o + 4) = LAYER(*(int *)(o + 0xdc), *(float *)(o + 4), o[8]); break;
                case 1: fsel = LAYER(*(int *)(o + 0xdc), *(float *)(o + 4), 1); break;
                case 2: fsel = LAYER(*(int *)(o + 0xdc), *(float *)(o + 4), 2); break;
                case 3: fsel = LAYER(*(int *)(o + 0xdc), *(float *)(o + 4), 3); break;
                case 4: fsel = LAYER(*(int *)(o + 0xdc), *(float *)(o + 4), 4); break;
                case 5: fsel = LAYER(*(int *)(o + 0xdc), *(float *)(o + 4), 5); break;
                case 6: fsel = LAYER(*(int *)(o + 0xdc), *(float *)(o + 4), 6); break;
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
                if ((unsigned int)*tbl <= e->frame)
                    e->frame = 0;
                idx = tbl[e->frame + 1];
                p = (char *)actor_getCharSpriteTable(*(unsigned short *)(o + 0xea)) + idx;
                e->w0 = g_9b9e00;
                if (s6[0x3d]) {
                    out.w14 = 0;
                    out.w18 = -1;
                    if (*(int *)(o + 0xdc) & 0x80000)
                        out.w18 = *(int *)(*(char **)((char *)side_getMemberTask(*(int *)(o + 0xdc)) + 16) + (int)i * 0x28 + 0x29c);
                }
                w = *(unsigned int *)p;
                e->b13 = w;
                hi = w >> 16;
                e->b14 = w >> 8;
                e->b16 = hi;
                e->b17 = w >> 24;
                a240 = (unsigned char)hi;
                a224 = (unsigned char)(w >> 24);
                r316 = FUN_0012efd0(o, (unsigned char *)e, o[0x298], *(unsigned short *)(o + 0x292));
                i288 = *(int *)(s6 + 0x28);
                if (((unsigned char *)e)[0x1d] != 255)
                    s5 = ((unsigned char *)e)[0x1d];
                else
                    s5 = ((unsigned char *)e)[0x1c];
                if (!(*(int *)(o + 0x270) & 0x49200) && !(*(int *)(o + 0x270) & 0x200000))
                    gfx_stepAlphaRamp((unsigned char *)e->ramp);
                if (*(int *)(o + 0xdc) & 0x70000) {
                    s5 = 255;
                    i288 = 0;
                }
                out.h8 = e->frame;
                out.b30 = e->b15 ^ o[0x8c];
                if (out.b30 & 2)
                    sx = (short)(x - (short)(e->dx * fx));
                else
                    sx = (short)(x + (short)(e->dx * fx));
                if (out.b30 & 1)
                    sy = (short)(y - (short)(e->dy * fy));
                else
                    sy = (short)(y + (short)(e->dy * fy));
                out.b36 = 1;
                out.x = *(short *)o;
                out.y = *(short *)(o + 2);
                out.f38 = LAYER(*(int *)(o + 0xdc), *(float *)(o + 4), 8);
                if (!(*(int *)(o + 0xdc) & 0x300))
                    out.b36 = 0;
                else if (*(int *)(o + 0x48c) & 0x8000)
                    out.b36 = 0;
                else if (o[0x4f0] & 0x80)
                    out.b36 = 0;
                else if (i)
                    out.b36 = 0;
                else if (!e->b1c)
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
                sx = sx - g_cam.viewLeft;
                sy = sy - g_cam.viewTop;
                gfx_queueSpriteWithOverlay(fx, fy, fsel, sx, sy, e->b14, a240, a224, out.b30, r316, cr, p + 4, &out, s7, s6[0x3d], s5, i288);
            }
            e++;
        }
    }
}
