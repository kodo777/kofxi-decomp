/* NON-MATCHING best attempt: best 83.5%: int param + index form tbl[i-1]/tbl[i] (83.5%, table addr gets +2 offset, -2 load); locals mask=arg,id=arg (u16/u8) hoist both andi and drop loop-1 nop like target but schedule them before the g_1dde891 store (65.8%), int locals 71.1%; remaining: loop-2 lui/addiu pairing (target lui t,lui p,move,addiu,addiu) and target's nop after p++ in loop 2; next: locals + loop-1 index form, *p=i;p++ split */
#include "symbols.h"

/* FUN_0033c460 0x33C460, 176 bytes
 * Index form below: 83.5%. Variant with locals `mask = arg; id = arg;` (u16/u8, int param, pointer t)
 * placed after the six stores: 65.8%, but it removes the loop-1 nop and hoists both andi early like the
 * target (only too early: target interleaves them after the g_1dde891 store); int locals 71.1%.
 */
void FUN_0033c460(int arg)
{
    int i;
    unsigned char *p;

    g_1dde890 = 0;
    g_1dde891 = 0;
    g_1dde892 = 0;
    g_1dde893 = 0;
    g_1dde894 = 0;
    g_1dde895 = 0;
    for (i = 1; i < 9; i++) {
        if ((unsigned char)arg == g_3d33d2[i - 1]) {
            g_1dde890 = i;
        }
    }
    p = &g_1dde891;
    for (i = 0; i < 7; i++) {
        if ((unsigned short)arg & g_3d33b8[i]) {
            *p++ = i;
        }
    }
}
