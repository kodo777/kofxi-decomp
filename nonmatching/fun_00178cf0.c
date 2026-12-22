/* NON-MATCHING best attempt: best 99.6% (5476 vs 5476 bytes, equal length): focused pass 2026-12-22 (permuter hint): as the 98.9% attempt, plus 'c[1] = o->f28;' moved from the rotate block to right after 'id = o->f19;' (behaviour-preserving: nothing writes o->f28 before, line 95 reads it too). That keeps a0 live past the table address, so the target's prelude shape appears (address first, bne + bnel with the andi copy); left: prelude registers (address a1 vs a2, id a2 vs t0, move s2,a0 not in the bne slot) and the f28 load/store sitting in block 0 instead of 0x14DC. The target reads nothing early: something else keeps a0 (and a1) live over the address; colorsolve has no findings. Earlier: divcheck.h, ptrs[] stored then passed to the rotate call, (id & 0xFF) depth, (g_9bb570 & 0xFF) block-2 index, one-expression col2, loop body x,y,z,ptrs, ratio after depth, y2 before x2. */
#include "symbols.h"
#include "divcheck.h"

extern unsigned char g_9bb581[];

typedef struct {
    unsigned char flag;
    char pad1[3];
    int angle;
    unsigned char c1[3];
    unsigned char c2[3];
} Grad178CF0;

typedef struct {
    float x, y, z;
    int color;
} Vtx178CF0;

typedef struct {
    float x, y, z;
} Vec178CF0;

typedef struct {
    char pad0[0x19];
    unsigned char f19;
    char pad1A[0xA];
    float f24;
    float f28;
    float f2C;
    short f30[2];
    char pad34[8];
    short f3C;
    short f3E;
    short f40;
    short f42;
    unsigned char f44;
    unsigned char f45;
    unsigned short f46;
    unsigned short f48;
    char pad4A[0x62];
    unsigned char fAC;
    char padAD[3];
    int fB0;
    char padB4[0xC];
    Grad178CF0 grad;
} Obj178CF0;

static inline float mix(unsigned int a, unsigned int b, float wa, float wb)
{
    return a * wa + b * wb;
}

static inline int pack(int a, unsigned short r, unsigned short g, unsigned short b)
{
    return (a << 24) | ((r & 0xFF) << 16) | ((g & 0xFF) << 8) | (b & 0xFF);
}

/* FUN_00178cf0 0x178CF0, 5488 bytes */
void FUN_00178cf0(Obj178CF0 *o)
{
    Grad178CF0 *gr;
    short *tm;
    float depth;
    float ratio = 1.0f;
    float t, u;
    int x, y, y2, x2;
    int left, top;
    int alpha;
    int rot, angle;
    int col, col2;
    int i;
    int ang[3];
    float c[3];
    Vtx178CF0 quad[4];
    Vec178CF0 in[4];
    float *ptrs[4];
    unsigned short r1, g1, b1, r2, g2, b2;
    float fg, fb;
    unsigned char id;

    id = o->f19;
    c[1] = o->f28;
    if (*(signed char *)&g_9bb580[id * 2] == 1 && id == g_9bb570 && o->fAC != 0xFF) {
        return;
    }
    gr = &o->grad;
    tm = o->f30;
    depth = 0.01 * (float)((id & 0xFF) + 200);
    o->f2C = depth;
    quad[0].z = depth;
    quad[1].z = depth;
    quad[2].z = depth;
    quad[3].z = depth;
    x = (int)o->f24 - ((o->f40 * o->f46) >> 8);
    y = (int)o->f28 - ((o->f42 * o->f48) >> 8);
    x2 = x + o->f3E;
    y2 = y + o->f3C;
    if (x2 < 0 || x > 640) {
        return;
    }
    if (y2 < 0 || y > 480) {
        return;
    }
    alpha = o->fAC;
    if (alpha) {
        rot = o->fB0;
        angle = gr->angle;
        t = tm[0] / (tm[0] + tm[1]);
        u = 1.0f - t;
        {
            unsigned int r = gr->c1[0];
            unsigned int g = gr->c1[1];
            unsigned int b = gr->c1[2];
            col = (alpha << 24) | (r << 16) | (g << 8) | b;
            if (o->f19 < g_9bb570 && *(signed char *)&g_9bb580[g_9bb570 * 2] == 1) {
                ratio = (0xFF - g_9bb581[g_9bb570 * 2]) / 255.0f;
                col = (alpha << 24) | ((unsigned int)(r * ratio) << 16) | ((unsigned int)(g * ratio) << 8) | (unsigned int)(b * ratio);
            }
        }
        quad[0].color = col;
        quad[1].color = col;
        quad[2].color = col;
        quad[3].color = col;
        if (gr->flag) {
            unsigned int r = gr->c2[0];
            unsigned int g = gr->c2[1];
            unsigned int b = gr->c2[2];
            col2 = (alpha << 24) | (r << 16) | (g << 8) | b;
            if (o->f19 < g_9bb570 && *(signed char *)&g_9bb580[(g_9bb570 & 0xFF) * 2] == 1) {
                col2 = (alpha << 24) | ((unsigned int)(r * ratio) << 16) | ((unsigned int)(g * ratio) << 8) | (unsigned int)(b * ratio);
            }
            switch (angle) {
            case 0:
                quad[2].color = col2;
                quad[3].color = col2;
                break;
            case 45:
                r1 = mix(gr->c1[0], r, t, u);
                fg = mix(gr->c1[1], gr->c1[1], t, u);
                g1 = fg;
                fb = mix(b, b, t, u);
                b1 = fb;
                r2 = mix(gr->c1[0], r, u, t);
                g2 = fg;
                b2 = fb;
                quad[1].color = pack(alpha, r1, g1, b1);
                quad[2].color = pack(alpha, r2, g2, b2);
                break;
            case 90:
                quad[1].color = col2;
                quad[3].color = col2;
                break;
            case 135:
                r1 = mix(gr->c1[0], r, t, u);
                fg = mix(gr->c1[1], gr->c1[1], t, u);
                g1 = fg;
                fb = mix(b, b, t, u);
                b1 = fb;
                r2 = mix(gr->c1[0], r, u, t);
                g2 = fg;
                b2 = fb;
                quad[1].color = col2;
                quad[0].color = pack(alpha, r2, g2, b2);
                quad[3].color = pack(alpha, r1, g1, b1);
                break;
            case 180:
                quad[0].color = col2;
                quad[1].color = col2;
                break;
            case 225:
                r1 = mix(gr->c1[0], r, t, u);
                fg = mix(gr->c1[1], gr->c1[1], t, u);
                g1 = fg;
                fb = mix(b, b, t, u);
                b1 = fb;
                r2 = mix(gr->c1[0], r, u, t);
                g2 = fg;
                b2 = fb;
                quad[0].color = col2;
                quad[1].color = pack(alpha, r2, g2, b2);
                quad[2].color = pack(alpha, r1, g1, b1);
                break;
            case 270:
                quad[0].color = col2;
                quad[2].color = col2;
                break;
            case 315:
                r1 = mix(gr->c1[0], r, t, u);
                fg = mix(gr->c1[1], gr->c1[1], t, u);
                g1 = fg;
                fb = mix(b, b, t, u);
                b1 = fb;
                r2 = mix(gr->c1[0], r, u, t);
                g2 = fg;
                b2 = fb;
                quad[2].color = col2;
                quad[0].color = pack(alpha, r1, g1, b1);
                quad[3].color = pack(alpha, r2, g2, b2);
                break;
            }
        }
        ang[0] = 0;
        ang[1] = 0;
        ang[2] = rot;
        if (o->f44) {
            left = x2;
            x2 = x;
            x = x + o->f3E;
        }
        if (o->f45) {
            top = y2;
            y2 = y;
            y = y + o->f3C;
        }
        quad[0].x = x;
        quad[1].x = x;
        quad[0].y = y;
        quad[2].y = y;
        quad[1].y = y2;
        quad[3].y = y2;
        quad[2].x = x2;
        quad[3].x = x2;
        if (rot) {
            c[0] = o->f24;
            c[2] = o->f2C;
            for (i = 0; i < 4; i++) {
                in[i].x = quad[i].x;
                in[i].y = quad[i].y;
                in[i].z = depth;
                ptrs[i] = &quad[i].x;
                math_rotatePointAroundPivot(c, &in[i].x, ang, ptrs[i]);
            }
        }
        gfx_queuePolygon(quad, 4);
    }
}
