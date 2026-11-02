/* NON-MATCHING best attempt: best 91.2%: only diff is delay slot: target beqzl with 'lui v0,5' in slot (else-block lui hoisted), ours plain beqz+nop and lui after. Tried if/else order, early return, 0x50000|0xF, hoisted local, ternary ?: with comma exprs, else do{}while(0). Untried: unsigned type for g_92f0f8, different debug_printfStub prototype */
#include "symbols.h"

extern char s_3dd100[];
void FUN_001a0560(void);
void debug_printfStub(int a0, int a1, ...);

/* fun_00152220 0x152220, 112 bytes */
void FUN_00152220(int a0)
{
    if ((unsigned)g_92f0f8 < 64) {
        g_92eff0[g_92f0f8++] = a0;
    } else do {
        debug_printfStub(0x5000F, (int)s_3dd100);
        FUN_001a0560();
    } while (0);
}
