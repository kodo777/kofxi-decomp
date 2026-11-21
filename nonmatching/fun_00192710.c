/* NON-MATCHING best attempt: best 97.5%: switch cases in source order 0,1,0x10,0x11,0x12,0x20,0x21,0x30,0x31 plus explicit empty case 0x40/0x50 breaks (CW compares in reverse source order; 94.5->97.5), side branches written if (side != 0) {..} else {..} (92.7->94.5); remaining: vec loop regs (target v1=tbl ptr, a0=s6 ptr, a1 counter, dsll32/dsra32 re-sign-extend of vec[i].a before >=2, n-1 duplicated into both if/else arms), slti at vs v1 for B7>=100 (100<=B7 flip did not help), move s3,zero scheduled inside copy loop */
#include "symbols.h"

extern void FUN_001924d0(unsigned char *p);
extern int FUN_00323b40(int a, int b);
extern void FUN_0019fe60(int side);
extern void side_addI44(int side, int n);

typedef struct Task192710 { int pad[4]; unsigned char *p; } Task192710;

#define B7 (*(unsigned char *)((char *)&g_sides[0].b07 + side * 0x248))
#define B8 (*(unsigned char *)((char *)&g_sides[0].b08 + side * 0x248))
#define B9 (*(unsigned char *)((char *)&g_sides[0].b09 + side * 0x248))

/* FUN_00192710 0x192710, 1616 bytes */
void FUN_00192710(Task192710 *t)
{
    int tbl[33] = {
        300, 200, 0, 600, 500, 0, 0, 0, 0, 1000, 600, 0,
        1000, 600, 0, 2000, 800, 0, 4000, 800, 0, 5000, 1000, 2,
        6000, 1500, 2, 8000, 2000, 3, 9000, 2500, 3
    };
    unsigned char *p;
    int side;
    Side *s;
    int flags;

    flags = 0;
    p = t->p;
    side = p[0];
    s = &g_sides[side];

    if (B7 == 2 && B8 == 1) {
        if (100 <= B7) B7 = 99;
        B9 = B7;
        p[1] = 0;
    } else if (B7 >= 3 && B7 != B8) {
        if (100 <= B7) B7 = 99;
        B9 = B7;
        if (p[1] != 0 && p[1] != 1) {
            p[1] = 16;
            flags = 1;
            if ((B7 / 10) % 10 != (B8 / 10) % 10) flags |= 2;
        }
    } else if (B7 == 0 && B8 >= 2) {
        B9 = B8;
        if (p[1] == 0x12) p[1] = 0x20;
    } else if (B7 == 0 && p[1] == 0x12) {
        p[1] = 0x20;
    }

    if (B7 == 0 && (int)B8 >= 0) {
        int sum = 0;
        int i;
        int *e = tbl;
        for (i = 0; i < 11; i++, e += 3) {
            short a = s->vec[i].a;
            if (a != 0) {
                sum += e[0];
                if (a >= 2) {
                    int n;
                    if (s->vec[i].c != 0) n = s->vec[i].b + e[2];
                    else n = s->vec[i].b;
                    sum += (n - 1) * e[1];
                }
            }
        }
        if (sum != 0) {
            side_addI44(side, sum);
            s->i48 = sum;
            FUN_0019fe60(side);
        }
    }

    switch (p[1]) {
    case 0:
        if (side != 0) {
            FUN_00323890(0x20, 1, 2);
            p[2] = 0x20;
        } else {
            FUN_00323890(0x19, 1, 2);
            p[2] = 0x19;
        }
        p[1] = 1;
    case 1:
        FUN_001924d0(p);
        if (FUN_00323b40(p[2], 2) != 0) p[1] = 0x10;
        break;
    case 0x10:
        if (side != 0) {
            FUN_00323890(0x24, 1, 2);
            FUN_00323890(0x1f, 1, 2);
            if (flags & 2) FUN_00323890(0x22, 1, 2);
            p[2] = 0x1f;
        } else {
            FUN_00323890(0x23, 1, 2);
            FUN_00323890(0x18, 1, 2);
            if (flags & 2) FUN_00323890(0x1b, 1, 2);
            p[2] = 0x18;
        }
        p[1] = 0x11;
    case 0x11:
        FUN_001924d0(p);
        if (FUN_00323b40(p[2], 2) != 0) p[1] = 0x12;
        break;
    case 0x12:
        FUN_001924d0(p);
        break;
    case 0x20:
        if (side != 0) {
            FUN_00323890(0x21, 1, 2);
            p[2] = 0x21;
        } else {
            FUN_00323890(0x1a, 1, 2);
            p[2] = 0x1a;
        }
        p[1] = 0x21;
    case 0x21:
        FUN_001924d0(p);
        if (FUN_00323b40(p[2], 2) != 0) p[1] = 0x30;
        break;
    case 0x30:
        if (B9 >= 30) {
            if (side != 0) {
                FUN_00323890(0x1d, 1, 2);
                p[2] = 0x1d;
            } else {
                FUN_00323890(0x16, 1, 2);
                p[2] = 0x16;
            }
        } else if (B9 >= 20) {
            if (side != 0) {
                FUN_00323890(0x1c, 1, 2);
                p[2] = 0x1c;
            } else {
                FUN_00323890(0x15, 1, 2);
                p[2] = 0x15;
            }
        } else if (B9 >= 10) {
            if (side != 0) {
                FUN_00323890(0x1e, 1, 2);
                p[2] = 0x1e;
            } else {
                FUN_00323890(0x17, 1, 2);
                p[2] = 0x17;
            }
        }
        p[1] = 0x31;
    case 0x31:
        FUN_001924d0(p);
        if (FUN_00323b40(p[2], 2) != 0) p[1] = 0x40;
        break;
    case 0x40:
        break;
    case 0x50:
        break;
    }
    B8 = B7;
}
