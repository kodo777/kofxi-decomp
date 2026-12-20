/* NON-MATCHING best attempt: no new gain: extra unsigned int wci/wai conversion locals (from wc or r->wc) and double cast keep 98.6% (2624/2624); int wci drops to 96.5%/2576. */
/* NON-MATCHING best attempt: best 98.6%: locals 'unsigned short wc = r->wc; unsigned short wa = r->wa;' (wc declared first) used for u/v and the wa/wc args fixes the zext order in the 31b0d0/31ad50 arg setup (andi a0,a1 / andi a2,a2 now match), but wa/wc regs are swapped (ours wa=a1, wc=a2) and the wc load is hoisted early (lhu a1,0xc at +0x758 instead of before its conversion) with an extra andi v1 before the wc unsigned->float. Declaring wa first: 98.2% (zext order wrong again). Tried, no gain: inline assignment (wa = r->wa) in the u/v expressions (copy-propagated, = 98.4 baseline); only wc as local after u (98.4); 'unsigned int wc' local inside the b0d0 branch (98.5, changes loads, 4 bytes short); u without (unsigned int) cast (no change). Next: keep wc-first locals, make the wc conversion not need andi (e.g. int/unsigned int local for wc only in the conversion) or permuter on this 98.6 base. */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define director_setQuadUv FUN_00323ba0_shared_h
#include "symbols.h"
#undef director_setQuadUv
extern int director_setQuadUv();   /* called undeclared in this attempt */
#include "camera.h"
#include "gamemode.h"
#include "settings.h"

extern T_1dcd810 *director_getSpriteSlot(int a, int b);

typedef struct Rec327240 {
    unsigned short w0;
    unsigned short w2;
    unsigned char b4;
    char pad5;
    unsigned short w6;
    unsigned short w8;
    unsigned short wa;
    unsigned short wc;
} Rec327240;

typedef struct Sub327240 {
    int z;
    int *ptr;
    float v[28];
    int i78;
    int i7c;
    short s80;
    char pad82[4];
    short s86;
    short s88;
    unsigned char b8a;
    unsigned char b8b;
    unsigned char b8c;
    char pad8d[2];
    unsigned char b8f;
    unsigned char b90;
    char pad91;
    unsigned short s92;
    unsigned short s94;
} Sub327240;

typedef struct Obj327240 {
    unsigned short st;
    short mode;
    char pad4[8];
    short ox;
    short oy;
    float f10;
    short x;
    short y;
    char pad18[4];
    unsigned char b1c;
    char pad1d[3];
    float fx;
    float fy;
    unsigned short w28;
    char pad2a[6];
    Sub327240 sub;
    char *tbl;
    char padcc[8];
    unsigned short d4;
    char padd6[4];
    unsigned short da;
    short dc;
    unsigned short de;
    unsigned short e0;
    unsigned short e2;
    char pade4[0x138 - 0xe4];
    int i138;
} Obj327240;

#define p (s->v)

void FUN_00327240(Obj327240 *o)
{
    int tbl[8] = { 8, 16, 32, 64, 128, 256, 512, 1024 };
    short *q;
    unsigned short idx;
    Rec327240 *r;
    Sub327240 *s;
    T_1dcd810 *e;
    short *rec;

    director_getBankBase(o->dc);
    rec = (short *)director_getCtrlSlot(o->da, o->dc);
    e = director_getSpriteSlot(o->da, o->dc);
    if (rec[5] != 0)
        return;
    if (o->mode != 0)
        o->st = FUN_003250e0(o->mode, o->st);
    o->x = o->ox + rec[3];
    o->y = o->oy + rec[4];
    if (o->st == 0xffff) {
        switch (o->mode) {
        case 280:
            g_cam.scrollX = 766 - o->x;
            g_cam.scrollY.v = 352 - o->y;
            FUN_0031f4c0();
            break;
        }
        return;
    }
    if (g_gameMode != 13) {
        if (o->tbl == s_35c960) {
            if (o->st == 9 || (o->st >= 10 && o->st <= 30))
                goto done;
        }
        if (o->tbl == s_35d470) {
            if (o->st == 67 || (o->st >= 57 && o->st <= 66))
                goto done;
            if ((g_settings.playStyle == 1 || g_settings.playStyle == 3) && o->st == 3)
                goto done;
        }
    } else {
        if (o->tbl == s_35d470 && g_settings.playStyle == 1) {
            if (o->st == 67 || (o->st >= 57 && o->st <= 66) || o->st == 3)
                goto done;
        }
    }
    r = &((Rec327240 *)o->tbl)[o->st];
    o->sub.z = 0;
    s = &o->sub;
    o->sub.ptr = (int *)e->b;
    idx = r->b4;
    q = (short *)(e->d + idx * 4);
    if (r->w0 != 0) {
        director_setQuadUv(p, 0, 0, (short)r->wa, (short)r->wc, q[0], q[1], o->i138);
        s->s92 = o->fx / (float)(unsigned int)r->wa * (float)tbl[s->b8f];
        s->s94 = o->fy / (float)(unsigned int)r->wc * (float)tbl[s->b90];
        FUN_00324000(p, o->x, o->y, (short)r->wa, (short)r->wc, s->s92, s->s94, o->d4, o->f10, o->e0, o->e2);
        director_setQuadAlpha((unsigned int *)p, o->b1c);
        switch (r->w2) {
        case 0:
            s->i78 = 0;
            break;
        case 1:
            s->i78 = 0;
            break;
        case 2:
            s->i78 = 0x2000;
            break;
        }
        s->i7c = 1;
        s->s80 = idx;
        s->s86 = 0;
        s->s88 = 0;
        s->b8a = 0;
        s->b8b = 3;
        s->b8c = 0;
    } else {
        director_setQuadUv(p, (short)r->w6, (short)r->w8,(short)r->wa, (short)r->wc, q[0], q[1], o->i138);
        FUN_00323c60(p, o->f10, o->x, o->y, (short)o->fx, (short)o->fy, o->d4, o->e0, o->e2, o->w28);
        director_setQuadAlpha((unsigned int *)p, o->b1c);
        if (o->w28 != 0)
            s->i78 = 0x2000;
        else {
            switch (r->w2) {
            case 0:
                s->i78 = 0;
                break;
            case 1:
                s->i78 = 0;
                break;
            case 2:
                s->i78 = 0x2000;
                break;
            }
        }
        s->i7c = 1;
        s->s80 = idx;
        s->s86 = 0;
        s->s88 = 0;
        s->b8a = 0;
        s->b8b = 0;
        s->b8c = 0;
    }
    switch (o->mode) {
    case 0:
        s->s80 = (short)idx;
        break;
    case 1:
        s->s80 = g_9b4484;
        break;
    case 2:
        s->s80 = g_9b4486;
        break;
    case 3:
        s->s80 = g_9b4488;
        break;
    case 4:
        s->s80 = g_9b4482;
        break;
    case 0x119: {
        g_9bc8a0 = p[0] - (float)g_cam.viewLeft;
        g_9bc8a4 = p[1] - (float)g_cam.viewTop;
        g_9bc8a8 = p[2];
        g_9bc8ac = p[7] - (float)g_cam.viewLeft;
        g_9bc8b0 = p[8] - (float)g_cam.viewTop;
        g_9bc8b4 = p[9];
        g_9bc8b8 = p[14] - (float)g_cam.viewLeft;
        g_9bc8bc = p[15] - (float)g_cam.viewTop;
        g_9bc8c0 = p[16];
        g_9bc8c4 = p[21] - (float)g_cam.viewLeft;
        g_9bc8c8 = p[22] - (float)g_cam.viewTop;
        g_9bc8cc = p[23];
        g_9bc8dc = o->b1c;
        return;
    }
    }
    if (o->tbl == s_3642b0 && o->st == 3) {
        g_9bc8d0 = p[0] - (float)g_cam.viewLeft;
        g_9bc8d4 = p[1] - (float)g_cam.viewTop;
    }
    {
        float *pv = s->v;
        int cx = (float)o->x - o->fx / 2.0f;
        int cy = (float)o->y - o->fy / 2.0f;
        unsigned short wc = r->wc;
        unsigned short wa = r->wa;
        float u = o->fx / (float)(unsigned int)wa;
        float v = o->fy / (float)(unsigned int)wc;
        if (o->e0 == 2) {
            p[0] -= (float)(g_cam.viewLeft + 320);
            p[1] -= (float)(g_cam.viewTop + 240);
            p[7] -= (float)(g_cam.viewLeft + 320);
            p[8] -= (float)(g_cam.viewTop + 240);
            p[14] -= (float)(g_cam.viewLeft + 320);
            p[15] -= (float)(g_cam.viewTop + 240);
            p[21] -= (float)(g_cam.viewLeft + 320);
            p[22] -= (float)(g_cam.viewTop + 240);
            FUN_0031b310(p, s->b8b, g_92ef68, s->s80 + 1);
        } else if (s->b8b == 3) {
            FUN_0031b0d0(((int *)(**(char ***)&s->ptr + s->s80 * 12))[2], pv[2], u, v, s->s80, ((int *)pv)[5], ((int *)pv)[6],cx, cy, o->d4, r->w6, r->w8, wa, wc);
        } else {
            FUN_0031ad50(((int *)(**(char ***)&s->ptr + s->s80 * 12))[2], pv[2], u, v, s->s80, ((int *)pv)[5], ((int *)pv)[6],cx, cy, o->d4, r->w6, r->w8, wa, wc, o->w28, o->de);
        }
    }
done:;
}
