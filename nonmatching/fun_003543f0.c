/* NON-MATCHING best attempt: best 98.2%: 16 bytes too long. Fixed: jump table via --rodata 0x405600 0x405638, case body order 8,9,13,11,12,7,10 after 3-6, inner switch ascending, case 2/3 nested ifs. Left: case 4 inner switch default needs 'b end; move v0,zero' (ours b end directly), case 6 and case 9 (slti at vs v0, g_9bda60>=2) and case 7 early-return branch shapes (bnez/nop vs bnezl), case 8 w100 tests */
#include "symbols.h"
#include "scene.h"
#include "challenge.h"

extern unsigned short g_3d9910[], g_3d9912[], g_3d9930[], g_3d9932[], g_3d9950[], g_3d9952[];
extern int FUN_00171ab0(int a);
extern void FUN_0016a220(int a, int b, int c, int d);
extern int FUN_00128ef8(void);
extern int FUN_00143620(void *o, int a);
extern void FUN_0013c3f0(void *o);
extern void FUN_00337cb0(int a, void *o);
extern void FUN_00140740(int a, void *o);
extern int FUN_0018a9f0(void *o, int a);
extern int FUN_0013e7f0(void *o, int a);

typedef struct Obj {
    char pad000[0x1c];
    int i1c;
    char pad020[0xdc - 0x20];
    int id;
    char pad0e0[0x208 - 0xe0];
    int i208;
    char pad20c[0x214 - 0x20c];
    int i214;
    char pad218[0x228 - 0x218];
    short s228;
    char pad22a[0x23c - 0x22a];
    unsigned int f23c;
    char pad240[0x24c - 0x240];
    short s24c;
    char pad24e[0x494 - 0x24e];
    unsigned int f494;
} Obj;

/* FUN_003543f0 0x3543F0, 1968 bytes */
int FUN_003543f0(Obj *o)
{
    int s0;
    unsigned r;
    int i;

    if (g_gameMode != 7) {
        return 1;
    }
    s0 = FUN_00171ab0(o->id);
    switch (g_challenge.w18) {
    case 0:
        break;
    case 1:
        return 0;
    case 2:
        if (!(o->f23c & 1)) {
            if (o->i1c < 0) {
                o->f23c |= 1;
                FUN_0016a220(s0, 0, 0x300, 1);
            }
        }
        o->i208 = 0;
        if (!(g_9bda70 & 3)) {
            o->f23c &= ~1;
        }
        return 0;
    case 3:
        if (FUN_00143620(o, 40)) {
            if (g_9bda70 & 0x7f) {
                if (FUN_00128ef8() % 16 == 0) {
                    o->f23c |= 0x20000;
                    o->s24c = 0;
                    o->s228 = 0;
                    FUN_0016a220(s0, 0, 0, 1);
                    r = 2.0 * FUN_00128ef8() / 2147483648.0;
                    if (r) {
                        FUN_0016a220(s0, 4, 1024, 1);
                    } else {
                        FUN_0016a220(s0, 4, 2048, 1);
                    }
                }
            }
        }
        return 0;
    case 4:
        if (g_9bda70 & 0x1f) {
            if (FUN_00128ef8() % 16 == 0) {
                FUN_0016a220(s0, 0, 256, 1);
                o->i214 = 1;
                FUN_00337cb0(10, o);
                r = 4.0 * FUN_00128ef8() / 2147483648.0;
                switch (r) {
                default:
                    return 0;
                case 0:
                    FUN_0016a220(s0, 0, 256, 1);
                    break;
                case 1:
                    FUN_0016a220(s0, 0, 1024, 1);
                    break;
                case 2:
                    FUN_0016a220(s0, 0, 512, 1);
                    break;
                case 3:
                    FUN_0016a220(s0, 0, 2048, 1);
                    break;
                }
            }
            return 0;
        }
        break;
    case 5:
        FUN_0013c3f0(o);
        o->i208 = 0;
        return 0;
    case 6:
        FUN_0013c3f0(o);
        if (!(g_challenge.flags & 0x40000)) {
            if (o->f494 & 0x400) {
                o->i214 = 1;
                FUN_00140740(8, o);
            }
            o->i208 = 0;
        } else if (!(o->f494 & 0x400)) {
            g_challenge.flags &= ~0x40000;
        }
        return 0;
    case 8:
        if (g_9bda70 & 0x1f) {
            FUN_0016a220(s0, 8, 0, 1);
            return 0;
        }
        i = g_9e9720 ^ 1;
        if (*(int *)((char *)&g_sides[0].w100[0] + i * 0x248) != 0) {
            return 0;
        }
        if (*(int *)((char *)&g_sides[0].w100[1] + i * 0x248) == 0) {
            r = 6.0 * FUN_00128ef8() / 2147483648.0;
            FUN_0016a220(s0, g_3d9910[r * 2], g_3d9912[r * 2], 1);
        }
        return 0;
    case 9:
        if (g_9bda70 & 0x3f) {
            i = g_9e9720 ^ 1;
            if (*(int *)((char *)&g_sides[0].w100[0] + i * 0x248) == 0 &&
                *(int *)((char *)&g_sides[0].w100[1] + i * 0x248) == 0 && g_9bda60 >= 2) {
                FUN_0016a220(s0, 54, 4096, 1);
            }
        }
        return 0;
    case 13:
        if (g_9bda70 & 0x7f) {
            FUN_0016a220(s0, 38, 4096, 1);
        }
        return 0;
    case 11:
        return 0;
    case 12:
        if (g_9bda70 & 0x1f) {
            return 0;
        }
        r = 2.0 * FUN_00128ef8() / 2147483648.0;
        if (r) {
            r = 8.0 * FUN_00128ef8() / 2147483648.0;
            FUN_0016a220(s0, g_3d9930[r * 2], g_3d9932[r * 2], 1);
        } else {
            r = 2.0 * FUN_00128ef8() / 2147483648.0;
            FUN_0016a220(s0, g_3d9950[r * 2], g_3d9952[r * 2], 1);
        }
        return 0;
    case 7:
        if (!(o->f494 & 1)) {
            return 0;
        }
        if (g_9bda70 & 1) {
            if ((unsigned char)FUN_0018a9f0(o, 0) == 0xff) {
                return 0;
            }
            if (FUN_0013e7f0(o, 0)) {
                o->i214 = 1;
                FUN_00140740(9, o);
            }
        } else {
            if ((unsigned char)FUN_0018a9f0(o, 1) == 0xff) {
                return 0;
            }
            if (FUN_0013e7f0(o, 1)) {
                o->i214 = 1;
                FUN_00140740(10, o);
            }
        }
        return 0;
    case 10:
        if ((*(int *)&g_challenge.w24) > 0) {
            FUN_0016a220(s0, 8, 0, 1);
            (*(int *)&g_challenge.w24) = (*(int *)&g_challenge.w24) - 1;
            return 0;
        }
        g_challenge.w18 = 0;
        break;
    default:
        break;
    }
    return 1;
}
