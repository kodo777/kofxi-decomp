/* NON-MATCHING best attempt: best 99.4%: viewTop lh scheduled after the first sub.s/swc1 instead of up front (target loads both viewLeft/viewTop before cvt), 4 bytes short; tried float/int temps for cx/cy, inline cvt; rest matches (jump table, 12 case blocks via g_bcN_k globals, x/y/colour/type switch) */
#include "symbols.h"
#include "camera.h"

typedef struct { float x, y, z, u, v; int col; int zero; } Vtx324;
typedef struct { int a; int b; Vtx324 v[4]; int c; int d; short e; short pad82[2]; short f86; short f88; unsigned char b8a; unsigned char b8b; unsigned char b8c; char tail[11]; } Q324;
typedef struct { unsigned short f0; short f2; unsigned short f4; short pad6; int f8; short fc; short fe; float f10; short f14; short f16; char pad18[4]; unsigned char f1c; char pad1d[3]; float f20; float f24; char pad28[8]; Q324 q; char *pc8; char pad_cc[8]; unsigned short fd4; char pad_d6[4]; unsigned short fda; short fdc; } S324;

typedef struct { float x, y, z; int col; } Out324;

#define DECL(n) extern float g_bc##n##_0, g_bc##n##_1, g_bc##n##_2, g_bc##n##_3, g_bc##n##_4, g_bc##n##_5, g_bc##n##_6, g_bc##n##_7, g_bc##n##_8, g_bc##n##_9, g_bc##n##_10, g_bc##n##_11; extern short g_bc##n##_s;
DECL(1) DECL(2) DECL(3) DECL(4) DECL(5) DECL(6) DECL(7) DECL(8) DECL(9) DECL(10) DECL(11) DECL(12)

#define CP(n) \
    g_bc##n##_0 = q->v[0].x; g_bc##n##_1 = q->v[0].y; g_bc##n##_2 = q->v[0].z; \
    g_bc##n##_3 = q->v[1].x; g_bc##n##_4 = q->v[1].y; g_bc##n##_5 = q->v[1].z; \
    g_bc##n##_6 = q->v[2].x; g_bc##n##_7 = q->v[2].y; g_bc##n##_8 = q->v[2].z; \
    g_bc##n##_9 = q->v[3].x; g_bc##n##_10 = q->v[3].y; g_bc##n##_11 = q->v[3].z; \
    g_bc##n##_s = s->f1c;

extern short *FUN_00321fe0(int a, int b);
extern short *FUN_00321f90(int a, int b);
extern void FUN_00312b40(void *src, int n);
extern void FUN_00314430(int, float, float, float, float, float, int);
extern float math_fabsf(float f);

/* FUN_00324260 0x324260, 3024 bytes */
void FUN_00324260(S324 *s)
{
    Q324 *q;
    short *r, *r2;
    char *e;
    int ok = 0;
    int t, c;
    unsigned fl;
    float X, Y, cx, cy;

    r = FUN_00321f90(s->fda, s->fdc);
    r2 = FUN_00321fe0(s->fda, s->fdc);
    if (r[5] != 0) return;
    e = s->pc8 + s->f0 * 14;
    q = &s->q;
    s->q.a = 0;
    s->q.b = *(int *)(r2 + 2);
    s->f14 = s->fc + r[3];
    s->f16 = s->fe + r[4];
    fl = s->fd4;
    if (fl & 1) {
        X = (float)(s->f14 + g_cam.viewLeft);
        q->v[2].x = X;
        q->v[3].x = X;
        q->v[1].x = q->v[0].x = q->v[2].x + s->f20;
    } else {
        X = (float)(s->f14 + g_cam.viewLeft);
        q->v[0].x = X;
        q->v[1].x = X;
        q->v[3].x = q->v[2].x = q->v[0].x + s->f20;
    }
    if (fl & 2) {
        Y = (float)(s->f16 + g_cam.viewTop);
        q->v[1].y = Y;
        q->v[2].y = q->v[0].y += s->f24;
        q->v[3].y = q->v[1].y;
    } else {
        Y = (float)(s->f16 + g_cam.viewTop);
        q->v[0].y = Y;
        q->v[1].y = Y + s->f24;
        q->v[2].y = q->v[0].y;
        q->v[3].y = q->v[1].y;
    }
    q->v[0].z = s->f10;
    q->v[1].z = s->f10;
    q->v[2].z = s->f10;
    q->v[3].z = s->f10;
    c = (s->f1c << 24) | (s->f8 & 0xffffff);
    q->v[0].col = c;
    q->v[0].zero = 0;
    q->v[1].col = c;
    q->v[1].zero = 0;
    q->v[2].col = c;
    q->v[2].zero = 0;
    q->v[3].col = c;
    q->v[3].zero = 0;
    t = ((unsigned short *)e)[1];
    switch (t) {
    case 0:
        q->c = 0;
        break;
    case 1:
        q->c = 0;
        break;
    case 2:
        q->c = 0x2000;
    }
    q->d = 1;
    q->e = ((unsigned short *)e)[2];
    q->f86 = 0;
    q->f88 = 0;
    q->b8a = 0;
    q->b8c = 0;
    switch (s->f4) {
    case 0:
        q->b8b = 2;
        ok = 1;
        break;
    case 1:
        q->b8b = 1;
        switch (s->f2) {
        case 1: CP(1) break;
        case 2: CP(2) break;
        case 3: CP(3) break;
        case 4: CP(4) break;
        case 5: CP(5) break;
        case 6: CP(6) break;
        case 7: CP(7) break;
        case 8: CP(8) break;
        case 9: CP(9) break;
        case 10: CP(10) break;
        case 11: CP(11) break;
        case 12: CP(12) break;
        case 0:
            ok = 1;
            break;
        default:
            ok = 1;
        }
        break;
    case 2:
    case 3:
        ok = 1;
        q->b8b = ok;
    }
    if (ok) {
        if (q->b8b == 1) {
            Out324 o[4];
            int lx = g_cam.viewLeft;
            int ly = g_cam.viewTop;
            o[0].x = q->v[0].x - (cx = (float)lx);
            o[0].y = q->v[0].y - (cy = (float)ly);
            o[0].z = q->v[0].z;
            o[0].col = q->v[0].col;
            o[1].x = q->v[1].x - cx;
            o[1].y = q->v[1].y - cy;
            o[1].z = q->v[1].z;
            o[1].col = q->v[1].col;
            o[2].x = q->v[2].x - cx;
            o[2].y = q->v[2].y - cy;
            o[2].z = q->v[2].z;
            o[2].col = q->v[2].col;
            o[3].x = q->v[3].x - cx;
            o[3].y = q->v[3].y - cy;
            o[3].z = q->v[3].z;
            o[3].col = q->v[3].col;
            FUN_00312b40(o, 4);
        } else {
            float dx = q->v[0].x - q->v[2].x;
            float px = q->v[0].x - (float)g_cam.viewLeft;
            float py = q->v[0].y - (float)g_cam.viewTop;
            FUN_00314430(q->v[0].col, 1.0f, px, py, q->v[0].z, math_fabsf(dx) / 2.0f, 56);
        }
    }
}
