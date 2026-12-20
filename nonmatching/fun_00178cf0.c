/* NON-MATCHING best attempt: best 95.9% (5448 vs 5476 bytes): angle cases now match (78.9->95.0%): mix() returns float, g/b mixes computed once into float locals fg/fb and converted twice (g1=fg; g2=fg) into function-scope u16 r1..b2, pack takes u16 params. Block-1 scaled col as one expression of (unsigned int)(r*ratio)<<16 casts; depth = 0.01 * (float)(f19+200) gives the target's fptodp. Left: (1) rotate loop: target stores ptrs[i]=&quad[i].x AND passes &quad[i].x in a3 (passing &quad[i].x alone drops the store and s4/0x110 frame; passing ptrs[i] reloads it) - try rotate(..., ptrs[i] = &quad[i].x); (2) prelude: target loads &g_9bb580 first, f19 compared un-masked then andi 0xff before +200; (3) block 1: target loads g_9bb570 after computing col (ours hoists it), block 2 reuses it with andi t3,0xff before the index (ours no andi) - try a u8/int local for g_9bb570 or reversed compare g_9bb570 > o->f19. */
#include "symbols.h"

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
    float ratio = 1.0f;
    float depth;
    float t, u;
    int x, y, x2, y2;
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

    if (*(signed char *)&g_9bb580[o->f19 * 2] == 1 && o->f19 == g_9bb570 && o->fAC != 0xFF) {
        return;
    }
    gr = &o->grad;
    tm = o->f30;
    depth = 0.01 * (float)(o->f19 + 200);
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
            if (o->f19 < g_9bb570 && *(signed char *)&g_9bb580[g_9bb570 * 2] == 1) {
                unsigned int sr = r * ratio;
                unsigned int sg = g * ratio;
                unsigned int sb = b * ratio;
                col2 = (alpha << 24) | (sr << 16) | (sg << 8) | sb;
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
            c[1] = o->f28;
            c[2] = o->f2C;
            for (i = 0; i < 4; i++) {
                in[i].x = quad[i].x;
                ptrs[i] = &quad[i].x;
                in[i].y = quad[i].y;
                in[i].z = depth;
                math_rotatePointAroundPivot(c, &in[i].x, ang, &quad[i].x);
            }
        }
        gfx_queuePolygon(quad, 4);
    }
}
