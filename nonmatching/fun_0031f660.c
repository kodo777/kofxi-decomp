/* NON-MATCHING best attempt: best 97.3%: unchanged (parked phase 2, 6 checks). optsweep hint '#pragma opt_propagation off' is worse through gap.sh (91.6%: same 908 bytes but the loops get a top test and every s-reg shifts; tail dead copies still missing). Key finding: putting loop+switch in a parameterless 'static inline int calc(void)' whose cases 'return' a value, clamp in the caller, DOES reproduce the dead branch-likely copies (clamp's dead 'slti v0,s7,16' appears) - but with 'int res=0' inside the helper and 'res=x; return res;' (95.9%, 932 bytes) the case-body 'move s7,x' sits before 'b clamp' with a nop slot instead of in the slot, and the out&0xF==0 path gets 'beqzl ...; move s7,zero' (return copy of the propagated 0); direct 'return m/l/h/0' with res only for fall-through: 89.4% (result in v0, frame 0x90). Same 97.3% as saved: void inline writing *pres with bare return; inline with goto out + single return. Next: inline returning value where return temp coalesces with a res that is live from the top (e.g. outer 'int res = 0;' passed in and returned: 'static inline int calc(int res)'), or permuter on the 95.9% inline shape */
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
