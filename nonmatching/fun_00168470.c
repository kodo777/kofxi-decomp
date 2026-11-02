/* NON-MATCHING best attempt: best 99.8%: nested if (r!=0){if(call)r=0;} return r with ushort r matches except first beqzl delay slot (target v0=0 and skips tail 'move v0,s0'; ours v0=s0). early-return, else-return, int/&0xFFFF variants were worse (34-95%) */
#include "symbols.h"

extern int FUN_00164c60(int, int, int);
extern int FUN_001667f0(int, int, int, int);

/* fun_00168470 0x168470, 112 bytes */
int FUN_00168470(int a0, int a1)
{
    int r = FUN_00164c60(a0, a1, 0) & 0xFFFF;

    if (r != 0) {
        if (FUN_001667f0(a0, a1, r, 0) != 0) {
            r = 0;
        }
        return r;
    }
    return 0;
}
