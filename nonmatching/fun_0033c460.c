/* NON-MATCHING best attempt: best 83.5%: loop 1 is g_3d33d0[i] i=1..8 (real table, shared with practice_updateInputComposer; same code as g_3d33d2[i-1]); u16 param + explicit table ptr t assigned before p fixes loop-2 lui order (t then p) but loses the andi hoist (79.8%); locals mask/id declared first hoist andi too early + extra andi in loop 2; remaining: hoist andi 0xffff/0xff after g_1dde891 store, drop loop-1 nop, target nop after p++ in loop 2; next: u16 param + t pointer + locals, pragma sweep (opt_propagation off / opt_common_subs off) */
#include "symbols.h"

/* FUN_0033c460 0x33C460, 176 bytes
 * Loop 1 uses the real table g_3d33d0[i] (i = 1..8; shared with practice_updateInputComposer): 83.5%, same code as the
 * old g_3d33d2[i-1] form but the correct table. Tried: locals mask=arg (u16), id=arg (u8) declared first:
 * andi hoisted too early plus an extra andi in loop 2 (worse). u16 param + explicit table pointer t set
 * before p: loop-2 lui order (t, then p) now like target but the andi pair is no longer hoisted (79.8%).
 * Earlier: locals placed after the six stores 65.8%, int locals 71.1%.
 */
extern unsigned short g_3d33d0[];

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
        if ((unsigned char)arg == g_3d33d0[i]) {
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
