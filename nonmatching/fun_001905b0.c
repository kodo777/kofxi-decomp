/* NON-MATCHING best attempt: best 99.5%: only diffs left: div temps use a4/a5 ($8/$9) where target uses t0/t1 ($12/$13) at the i38/112, i3c/112 block (block-scoped or function-scope v38/v3c both give a4/a5); and the 4 table initialisers emit own rodata @6..@12, so a real match needs fn.py start --rodata 0x364D40 0x364D98. Fixed this round: table decls BEFORE w/side (side*584 hoist + swc1 order, 92.2->96.5%); last switch with each empty case separate and source order ascending 0,1,0x10,0x11,0x20,0x21,0x30,0x31,0x40,0x41 (CW compare chain = reverse source order; merged empty labels broke it) -> 99.5% */
#include "symbols.h"
#include "scene.h"

extern unsigned char g_9bd9d8;
extern int FUN_00323b40(int a, int b);
extern void FUN_0018d010(int a, int b, unsigned char c);
extern void FUN_00190c00(int a);

typedef struct W {
    unsigned char side, s1, s2, s3, b4, n5, n6, n7, n8, pad9[3];
    int i0c;
    int i10;
} W;

/* FUN_001905b0 0x1905B0, 1616 bytes */
void FUN_001905b0(struct { char pad[0x10]; W *w; } *arg)
{
    int a[2][2] = {{0x3a, 0x3b}, {0x42, 0x43}};
    int b[2][2] = {{0x3c, 0x3f}, {0x44, 0x47}};
    int c[2][2] = {{0x3d, 0x40}, {0x45, 0x48}};
    int d[2][5] = {{0x3e, 0x41, 0, 0, 0}, {0, 0x46, 0x49, 0, 0}};
    W *w = arg->w;
    int side = w->side;
    int flags = 0;
    int v38, v3c;

    if (g_sides[side].b0a == 1) {
        int f = g_9bd9d8;
        if (f & 2) {
            if ((g_sides[side].b40 & 3) == 3)
                g_sides[side].i38++;
            g_sides[side].b40++;
        }
        if (f & 4)
            g_sides[side].i3c = 0xe0;
    }
    FUN_0018d010(0, 0, side);
    FUN_0018d010(1, 0, side);
    v38 = g_sides[side].i38 / 112;
    v3c = g_sides[side].i3c / 112;
    if (w->i0c != v38) {
        w->i0c = v38;
        flags |= 1;
    }
    w->i10 = v3c;
    if (w->s1 != 0 && w->s1 != 1) {
        if (flags & 1)
            w->s2 = 0x10;
        if (g_1d4d918 & 4) {
            switch (w->i10) {
            case 0:
                if (w->s3 != 0 && w->s3 != 1)
                    w->s3 = 0;
                break;
            case 1:
                if (w->s3 != 0x10 && w->s3 != 0x11 && w->s3 != 0x20 && w->s3 != 0x21)
                    w->s3 = 0x20;
                break;
            case 2:
                if (w->s3 != 0x30 && w->s3 != 0x31 && w->s3 != 0x40 && w->s3 != 0x41)
                    w->s3 = 0x40;
                break;
            }
        } else {
            FUN_00190c00(side);
        }
    }
    switch (w->s1) {
    case 0:
        w->n5 = a[side][0];
        FUN_00323890(w->n5, 1, 2);
        w->s1 = 1;
        break;
    case 1:
        if (FUN_00323b40(w->n5, 2))
            w->s1 = 16;
        break;
    case 16:
        w->n5 = a[side][1];
        FUN_00323890(w->n5, 1, 2);
        w->s1 = 17;
        break;
    case 17:
        break;
    }
    switch (w->s2) {
    case 0:
        w->n6 = b[side][0];
        FUN_00323890(w->n6, 1, 2);
        w->s2 = 1;
        break;
    case 1:
        break;
    case 16:
        w->n6 = b[side][1];
        FUN_00323890(w->n6, 1, 2);
        w->s2 = 17;
        break;
    case 17:
        if (FUN_00323b40(w->n6, 2))
            w->s2 = 0;
        break;
    }
    switch (w->s3) {
    case 0:
        FUN_00190c00(side);
        w->s3 = 1;
        break;
    case 1:
        break;
    case 0x10:
        FUN_00190c00(side);
        w->n7 = c[side][0];
        FUN_00323890(w->n7, 1, 2);
        w->s3 = 0x11;
        break;
    case 0x11:
        break;
    case 0x20:
        FUN_00190c00(side);
        w->n7 = c[side][1];
        FUN_00323890(w->n7, 1, 2);
        w->s3 = 0x21;
        break;
    case 0x21:
        if (FUN_00323b40(w->n7, 2))
            w->s3 = 0x10;
        break;
    case 0x30:
        FUN_00190c00(side);
        w->n8 = d[side][0];
        FUN_00323890(w->n8, 1, 2);
        w->s3 = 0x31;
        break;
    case 0x31:
        break;
    case 0x40:
        FUN_00190c00(side);
        w->n8 = d[side][1];
        FUN_00323890(w->n8, 1, 2);
        w->s3 = 0x41;
        break;
    case 0x41:
        if (FUN_00323b40(w->n8, 2))
            w->s3 = 0x30;
        break;
    }
}
