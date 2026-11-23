/* NON-MATCHING best attempt: best 95.3%: switch with case 0/1 r=f(a,b,6/7);break, case 2: return 0, case 3: r=0;break, default r=f(a,b,6), return r (short r uninitialised) gives the exact block layout and descending tests. Only diff: case 3 block, target 'move v0,zero; b end; nop' (delay slot unfilled), ours puts move in the b delay slot (4 bytes short). Next try: case 3 value from a form CW will not hoist into the slot (int r with short return, r=c-3, r=(short)0, a temp, empty case 3 with goto) */
#include "symbols.h"

extern int FUN_0018e020(int, int, int);

/* FUN_0018c090 0x18C090, 144 bytes */
short FUN_0018c090(int a, int b, int c)
{
    short r;

    switch (c) {
    case 0:
        r = FUN_0018e020(a, b, 6);
        break;
    case 1:
        r = FUN_0018e020(a, b, 7);
        break;
    case 2:
        return 0;
    case 3:
        r = 0;
        break;
    default:
        r = FUN_0018e020(a, b, 6);
        break;
    }
    return r;
}
