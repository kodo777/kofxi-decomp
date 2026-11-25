/* NON-MATCHING best attempt: best 76.9%: with #pragma opt_propagation off (push/pop) the 0x4B400 constant now lives in a real reg (lui/ori a2 + addu, the old blocker fixed) at 76.5%: sz=16; off=0x4B400; b--; p=g_9eb7e8+off; p+=b*0x20400. Left: ours does b-- and b*0x20400 (sll 7/addu/sll 10) before lui/lw g_9eb7e8 and puts g in a1; target loads g into a3 first, then li t2 16, ori, b--, sll, sll s0=a*4, then addu g+off; ours also uses a4-a7 names vs t0-t3 (cosmetic). Tried with the pragma: p=g+off before sz/b-- (b-- went to new reg v1, worse); p=g; sz; off; b--; p+=off (66.0%). Untried with pragma: b-1 inline without b--, a*4 index local, opt_foldconstants off (neighbour 0x20B3F0 needed it) */
#include "symbols.h"

extern char g_1c0a390[];
extern char g_1c0a3f0[];
extern char *g_9eb7e8;
extern short g_39a850[][2];
extern short g_39a860[][2];
void FUN_001017f0(void *, void *);
void FUN_00101150(int, int);

#pragma push
#pragma opt_propagation off
/* FUN_0020c440 0x20C440, 272 bytes */
void FUN_0020c440(int a, int b)
{
    char *p;
    int sz;
    int off;
    if (b != 0) {
        sz = 16;
        off = 0x4B400;
        b--;
        p = g_9eb7e8 + off;
        p += b * 0x20400;
        FUN_001014c8(g_1c0a390, g_39a860[a][0], 1, 0, 0, 0, sz, sz);
        FUN_0010cee0(0);
        FUN_001017f0(g_1c0a390, p);
        FUN_00101150(0, 0);
        FUN_001014c8(g_1c0a3f0, g_39a850[a][0], 4, 19, 0, 0, 256, 512);
        FUN_0010cee0(0);
        FUN_001017f0(g_1c0a3f0, p + 0x400);
        FUN_00101150(0, 0);
    }
}
#pragma pop
