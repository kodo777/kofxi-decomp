/* NON-MATCHING best attempt: best 82.8%: (1) NEEDS RESTART WITH --rodata 0x3d0d20 0x3d0d40 (local int tbl[8]={8..1024} template at D_003D0D20; ours emits @6, so image cannot match without it). (2) calib g_9f9780/g_93f35a are wrong addresses: real ones are g_gameMode (0x9E9780) and g_settings.playStyle (0x92F35A); code now uses those. (3) FUN_00324000/FUN_00323c60 prototypes now take o->f10 (float, in f12); calls fixed. (4) Skip block now matches structurally (76->82.8%): nested if(tbl==A){if(st==9||(st>=10&&st<31)) goto done;} if(tbl==B){...goto done; if((ps==1||ps==3)&&st==3) goto done;} else-branch if(tbl==B&&ps==1){...} with done:; label at end; 0xffff block as switch(o->mode){case 280:} ; final call order if(b8b==3) b0d0 else ad50. Remaining: o in s1/sub in s0 (ours swapped); target computes r=&tbl[st] (andi/sll/subu in bnel delay slot) BEFORE o->sub.z=0 and e->d load; idx is sign-extended to short in a1 once (dsll32/dsra32 a1,s2) and reused for case 0 of mode switch; i78 switch/if order still differs (target: case2 -> 0x2000, 1/0 -> 0 with li v1,1 shared); mode switch case-body order. */
#include "symbols.h"
#include "camera.h"
#include "gamemode.h"
#include "settings.h"

extern T_1dcd810 *FUN_00321fe0(int a, int b);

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
    short *rec;
    T_1dcd810 *e;
    Sub327240 *s;
    Rec327240 *r;
    int idx;
    short *q;

    FUN_00321f70(o->dc);
    rec = (short *)FUN_00321f90(o->da, o->dc);
    e = FUN_00321fe0(o->da, o->dc);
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
            if (o->st == 9 || (o->st >= 10 && o->st < 31))
                goto done;
        }
        if (o->tbl == s_35d470) {
            if (o->st == 67 || (o->st >= 57 && o->st < 67))
                goto done;
            if ((g_settings.playStyle == 1 || g_settings.playStyle == 3) && o->st == 3)
                goto done;
        }
    } else {
        if (o->tbl == s_35d470 && g_settings.playStyle == 1) {
            if (o->st == 67 || (o->st >= 57 && o->st < 67) || o->st == 3)
                goto done;
        }
    }
    o->sub.z = 0;
    s = &o->sub;
    o->sub.ptr = (int *)e->b;
    r = &((Rec327240 *)o->tbl)[o->st];
    idx = r->b4;
    q = (short *)(e->d + idx * 4);
    if (r->w0 != 0) {
        FUN_00323ba0(p, 0, 0, (short)r->wa, (short)r->wc, q[0], q[1], o->i138);
        s->s92 = o->fx / (float)(unsigned int)r->wa * (float)tbl[s->b8f];
        s->s94 = o->fy / (float)(unsigned int)r->wc * (float)tbl[s->b90];
        FUN_00324000(p, o->x, o->y, (short)r->wa, (short)r->wc, s->s92, s->s94, o->d4, o->f10, o->e0, o->e2);
        FUN_00324230((unsigned int *)p, o->b1c);
        switch (r->w2) {
        case 2:
            s->i78 = 0x2000;
            break;
        case 1:
            s->i78 = 0;
            break;
        case 0:
            s->i78 = 0;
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
        FUN_00323ba0(p, r->w6, r->w8, (short)r->wa, (short)r->wc, q[0], q[1], o->i138);
        FUN_00323c60(p, o->f10, o->x, o->y, (short)o->fx, (short)o->fy, o->d4, o->e0, o->e2, o->w28);
        FUN_00324230((unsigned int *)p, o->b1c);
        if (o->w28 != 0)
            s->i78 = 0x2000;
        else {
            switch (r->w2) {
            case 2:
                s->i78 = 0x2000;
                break;
            case 1:
                s->i78 = 0;
                break;
            case 0:
                s->i78 = 0;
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
    case 0x119: {
        float fl = (float)g_cam.viewLeft;
        float ft = (float)g_cam.viewTop;
        g_9bc8a0 = p[0] - fl;
        g_9bc8a4 = p[1] - ft;
        g_9bc8a8 = p[2];
        g_9bc8ac = p[7] - fl;
        g_9bc8b0 = p[8] - ft;
        g_9bc8b4 = p[9];
        g_9bc8b8 = p[14] - fl;
        g_9bc8bc = p[15] - ft;
        g_9bc8c0 = p[16];
        g_9bc8c4 = p[21] - fl;
        g_9bc8c8 = p[22] - ft;
        g_9bc8cc = p[23];
        g_9bc8dc = o->b1c;
        return;
    }
    case 4:
        s->s80 = g_9b4482;
        break;
    case 3:
        s->s80 = g_9b4488;
        break;
    case 2:
        s->s80 = g_9b4486;
        break;
    case 1:
        s->s80 = g_9b4484;
        break;
    case 0:
        s->s80 = (short)idx;
        break;
    }
    if (o->tbl == s_3642b0 && o->st == 3) {
        g_9bc8d0 = p[0] - (float)g_cam.viewLeft;
        g_9bc8d4 = p[1] - (float)g_cam.viewTop;
    }
    {
        int cx = (float)o->x - o->fx / 2.0f;
        int cy = (float)o->y - o->fy / 2.0f;
        float u = o->fx / (float)(unsigned int)r->wa;
        float v = o->fy / (float)(unsigned int)r->wc;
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
            FUN_0031b0d0(((int *)(**(char ***)&s->ptr + s->s80 * 12))[2], p[2], u, v, s->s80, ((int *)p)[5], ((int *)p)[6], cx, cy, o->d4, r->w6, r->w8, r->wa, r->wc);
        } else {
            FUN_0031ad50(((int *)(**(char ***)&s->ptr + s->s80 * 12))[2], p[2], u, v, s->s80, ((int *)p)[5], ((int *)p)[6], cx, cy, o->d4, r->w6, r->w8, r->wa, r->wc, o->w28, o->de);
        }
    }
done:;
}
