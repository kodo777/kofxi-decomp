/* NON-MATCHING best attempt: best 97.3%: 'a <= g_cam.viewLeft + 160' (le instead of 'viewLeft+160 >= a', both uses) fixed slt-into-at and the +160 CSE, loop now matches (a4 vs t0 = same reg $8, naming only). Left: 24 bytes of dead branch-likely delay-slot copies the target keeps function-wide (subu at case 0x30, dsll32 s7 at cases 0x10/0x20, default 'move s7,zero' block after case 0x20, slti v0,s7,16 in clamp), like 0x1829d0. Tried without effect: goto clamp instead of break; static inline clamp with returns (worse tail); static inline switch helper with returns (worse, flags leaves s8, smaller frame). Untried: CW pragmas, return-in-case with duplicated clamp, permuter */
#include "symbols.h"
#include "camera.h"

typedef struct MemEnt { char pad[0x12]; short s12; char pad2[0x78]; unsigned char b8c; } MemEnt;
extern MemEnt *side_getMemberField10(int side, int member);

/* FUN_0031f660 0x31F660, 912 bytes */
int FUN_0031f660(void)
{
    int res = 0;
    int i, j;
    unsigned char flags = 0xFF;
    unsigned char out = 0;
    long hiL = 0, hiR = 0;
    long hi = 640;
    long lo = -640;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            MemEnt *e = side_getMemberField10(i, j);
            if (e != 0 && !(e->b8c & 8)) {
                short a = e->s12;
                short t;
                if (a < g_cam.viewLeft + 32) {
                    out |= 1;
                    t = a - (g_cam.viewLeft + 32);
                    if (t < (short)hiL) hiL = t;
                } else if (a <= g_cam.viewLeft + 160) {
                    out |= 4;
                    t = a - (g_cam.viewLeft + 160);
                    if (t < (short)hiL) hiL = t;
                }
                if (g_cam.viewRight - 32 < a) {
                    out |= 2;
                    t = a - (g_cam.viewRight - 32);
                    if ((short)hiR < t) hiR = t;
                } else if (a >= g_cam.viewRight - 160) {
                    out |= 8;
                    t = a - (g_cam.viewRight - 160);
                    if ((short)hiR < t) hiR = t;
                }
                if (a <= g_cam.viewLeft + 160) out |= 0x10;
                if (a >= g_cam.viewRight - 160) out |= 0x20;
                t = a - (g_cam.viewLeft + 32);
                if (t < (short)hi) hi = t;
                t = a - (g_cam.viewRight - 32);
                if ((short)lo < t) lo = t;
            }
        }
    }
    if (out & 0xF) {
        int l;
        int h;
        h = (short)hi;
        if (h <= 0) flags &= 0xF5;
        l = (short)lo;
        if (l >= 0) flags &= 0xFA;
        switch (out & 0x30) {
        case 0x30: {
            int d = l - h;
            short m = h + d / 2;
            if (m < 0 && (flags & 5)) res = m;
            else if (m > 0 && (flags & 0xA)) res = m;
            break;
        }
        case 0x10:
            res = (short)hiL;
            if (res < l) res = l;
            break;
        case 0x20:
            res = (short)hiR;
            if (h < res) res = h;
            break;
        default:
            res = 0;
            break;
        }
    }
    if (res < -15) res = -16;
    else if (res >= 16) res = 16;
    return res;
}
