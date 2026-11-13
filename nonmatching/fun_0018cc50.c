/* NON-MATCHING best attempt: best 96.3%: uninit locals x,y,z read from stack (o[3] trick), switch cases ascending; remaining: fp reg alloc (cvt.s.w fv1/mul operand order, tried const*x), case-body lh order for m=1/2 */
#include "symbols.h"

extern unsigned char *FUN_0018de30(int a, int b);
extern int FUN_00160f80(int a, int b, unsigned short x, unsigned short y, int e);
extern short D_364288;
extern short D_36428A;
extern short D_36428C;

/* FUN_0018cc50 0x18CC50, 560 bytes */
void FUN_0018cc50(unsigned short a, unsigned char m, unsigned char n, int e)
{
    short o[3];
    short def[3];
    short z, y, x;
    short *p;
    x = o[0]; y = o[1]; z = o[2];
    def[0] = D_364288;
    def[1] = D_36428A;
    def[2] = D_36428C;
    p = (short *)FUN_0018de30(a, 2);
    if (p == 0) p = def;
    switch (m) {
    case 0: y = p[1]; z = p[2]; x = 0; break;
    case 1: x = p[0]; z = p[2]; y = p[1]; break;
    case 2: y = p[1]; z = p[2]; x = -p[0]; break;
    }
    switch (n) {
    case 0: break;
    case 1: y = 0.67f * y; break;
    case 2: x = 1.5f * x; y = 0.67f * y; break;
    case 3: x = 1.6f * x; break;
    case 4: break;
    }
    FUN_00160f80(1, 3, x, 0, e);
    FUN_00160f80(2, 4, y, z, e);
}
