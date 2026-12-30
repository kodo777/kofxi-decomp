#include "symbols.h"
#include "camera.h"

typedef struct { float x, y, z, u, v; int col; int zero; } Vtx324;
typedef struct { int a; int b; Vtx324 v[4]; int c; int d; short e; short pad82[2]; short f86; short f88; unsigned char b8a; unsigned char b8b; unsigned char b8c; char tail[11]; } Q324;
typedef struct { unsigned short f0; short f2; unsigned short f4; short pad6; int f8; short fc; short fe; float f10; short f14; short f16; char pad18[4]; unsigned char f1c; char pad1d[3]; float f20; float f24; char pad28[8]; Q324 q; char *pc8; char pad_cc[8]; unsigned short fd4; char pad_d6[4]; unsigned short fda; short fdc; } S324;

typedef struct { float x, y, z; int col; } Out324;

/* copy the quad and its alpha into a HUD geometry slot (include/hud.h) */
#define CP(d) \
    (d).v[0].x = q->v[0].x; (d).v[0].y = q->v[0].y; (d).v[0].z = q->v[0].z; \
    (d).v[1].x = q->v[1].x; (d).v[1].y = q->v[1].y; (d).v[1].z = q->v[1].z; \
    (d).v[2].x = q->v[2].x; (d).v[2].y = q->v[2].y; (d).v[2].z = q->v[2].z; \
    (d).v[3].x = q->v[3].x; (d).v[3].y = q->v[3].y; (d).v[3].z = q->v[3].z; \
    (d).alpha = s->f1c;

extern short *director_getSpriteSlot(int a, int b);
extern short *director_getCtrlSlot(int a, int b);
extern void gfx_queueCircle(float, float, float, float, float, int, int);

/* director_drawShape 0x324260, 3024 bytes */
/* desc: Builds and queues a flat polygon or circle primitive for a director sprite. */
void director_drawShape(S324 *s)
{
    Q324 *q;
    short *r, *r2;
    char *e;
    int ok = 0;
    int t, c;
    unsigned fl;
    float X, Y, cx, cy;

    r = director_getCtrlSlot(s->fda, s->fdc);
    r2 = director_getSpriteSlot(s->fda, s->fdc);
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
        case 1: CP(g_bc1_0[0].member[0]) break;
        case 2: CP(g_bc1_0[0].member[1]) break;
        case 3: CP(g_bc1_0[0].member[2]) break;
        case 4: CP(g_bc1_0[1].member[0]) break;
        case 5: CP(g_bc1_0[1].member[1]) break;
        case 6: CP(g_bc1_0[1].member[2]) break;
        case 7: CP(g_bc7_0[0].gauge[0]) break;
        case 8: CP(g_bc7_0[1].gauge[0]) break;
        case 9: CP(g_bc7_0[0].gauge[1]) break;
        case 10: CP(g_bc7_0[1].gauge[1]) break;
        case 11: CP(g_bc11_0[0]) break;
        case 12: CP(g_bc11_0[1]) break;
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
            int lx = *(volatile short *)&g_cam.viewLeft;
            int ly = *(volatile short *)&g_cam.viewTop;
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
            gfx_queuePolygon(o, 4);
        } else {
            float dx = q->v[0].x - q->v[2].x;
            float px = q->v[0].x - (float)g_cam.viewLeft;
            float py = q->v[0].y - (float)g_cam.viewTop;
            gfx_queueCircle(1.0f, px, py, q->v[0].z, math_fabsf(dx) / 2.0f, q->v[0].col, 56);
        }
    }
}
