/* NON-MATCHING best attempt: best 96.4%: prologue flags (mode&3)^((mode>>6)&3) gets folded to a single &3 by CW (target keeps andi a1,a2,3 / andi a0,a0,3 / xor / andi 0xff, mode masked in a2); the dead 'if(px<0&&t!=0) t+=0' (bgez/andi/beqzl/addiu 0) is constant-folded away in our output (x and y axes), so 40 bytes short; tried lo/hi temporaries, int/uchar mode, t+0x10000-0x10000 */
#include "symbols.h"

extern float math_fabsf(float x);
extern int FUN_00161010(int a, int b);

typedef struct {
    short x;
    short y;
    char pad4[0x14];
    int v18;
    int v1c;
    int v20;
    int v24;
    int v28;
    int v2c;
    unsigned char c30;
    unsigned char c31;
    char pad32[2];
    int v34;
    int v38;
    char pad3c[0xc];
    int v48;
    int v4c;
    int v50;
    int v54;
    short s58;
    short s5a;
    int v5c;
    int v60;
    char pad64[4];
    int v68;
    int v6c;
    unsigned char c70;
    char pad71[3];
    int v74;
} S161040;

/* FUN_00161040 0x161040, 1120 bytes */
void FUN_00161040(S161040 *p, void *unused, unsigned char mode)
{
    unsigned char flags;
    int px, py, t;
    int lo, hi;
    lo = mode & 3;
    hi = (mode >> 6) & 3;
    flags = lo ^ hi;

    if (p->c30 & 0x10) {
        char s;
        px = (p->x << 16) + p->v48;
        s = p->s58 < 0 ? -1 : 1;
        if (flags & 2) {
            px = px + s * (p->v18 * 2);
        } else {
            px = px - s * (p->v18 * 2);
        }
        p->v5c += p->v18 * s;
        if (math_fabsf(p->s58) < math_fabsf(p->v5c / 65536)) {
            p->s58 = -p->s58;
        }
        p->v18 += p->v20;
    } else {
        if (flags & 2) {
            p->x += (short)(p->v28 * 2);
        } else {
            p->x -= (short)(p->v28 * 2);
        }
        p->v28 = 0;
        px = (p->x << 16) + p->v48;
        if (flags & 2) {
            px = px + p->v18 * 2;
        } else {
            px = px - p->v18 * 2;
        }
        if (p->c30 & 2) {
            p->v18 = FUN_00161010(p->v18, p->v34);
        } else if (p->c30 & 1) {
            p->v18 += p->v20;
        }
    }
    p->v50 = 0;
    t = px & 0xffff;
    if (px < 0 && t != 0) t = t + 0x10000 - 0x10000;
    p->v48 = t;
    p->x = px / 65536;
    if (px < 0 && p->v48 > 0) {
        p->v48 -= 0x10000;
    }

    if (p->c31 & 0x10) {
        char s;
        py = (p->y << 16) + p->v4c;
        s = p->s5a < 0 ? -1 : 1;
        if (flags & 1) {
            py = py + s * (p->v1c * 2);
        } else {
            py = py - s * (p->v1c * 2);
        }
        p->v60 += p->v1c * s;
        if (math_fabsf(p->s5a) < math_fabsf(p->v60 / 65536)) {
            p->s5a = -p->s5a;
        }
        p->v1c += p->v24;
    } else {
        if (flags & 1) {
            p->y += (short)(p->v2c * 2);
        } else {
            p->y -= (short)(p->v2c * 2);
        }
        p->v2c = 0;
        py = (p->y << 16) + p->v4c;
        if (flags & 1) {
            py = py + p->v1c * 2;
        } else {
            py = py - p->v1c * 2;
        }
        if (p->c31 & 2) {
            p->v1c = FUN_00161010(p->v1c, p->v38);
        } else if (p->c31 & 1) {
            p->v1c += p->v24;
        }
    }
    p->v54 = 0;
    t = py & 0xffff;
    if (py < 0 && t != 0) t = t + 0x10000 - 0x10000;
    p->v4c = t;
    p->y = py / 65536;

    if (p->c70) {
        p->v68 = FUN_00161010(p->v68, p->v74);
    } else {
        p->v68 += p->v6c;
    }
}
