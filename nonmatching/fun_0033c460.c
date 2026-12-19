/* NON-MATCHING best attempt: best 84.2% (was 83.5%): use g_3d33d2 table symbol directly and loop i=0..7 storing g_1dde890=i+1 (instead of g_3d33d0[i] for i=1..8); gets the g_3d33d2 reloc and closer loop schedule at 84.18%, 176 target vs 184 ours; remaining extra addiu i+1/nop and register swaps a3/a1 in second loop. */
#include "symbols.h"

/* FUN_0033c460 0x33C460, 176 bytes
 * Loop 1 uses the real table g_3d33d0[i] (i = 1..8; shared with practice_updateInputComposer): 83.5%, same code as the
 * old g_3d33d2[i-1] form but the correct table. Tried: locals mask=arg (u16), id=arg (u8) declared first:
 * andi hoisted too early plus an extra andi in loop 2 (worse). u16 param + explicit table pointer t set
 * before p: loop-2 lui order (t, then p) now like target but the andi pair is no longer hoisted (79.8%).
 * Earlier: locals placed after the six stores 65.8%, int locals 71.1%.
 * The code below is the 75.8% int-locals form (closer in structure: nops and andi registers right).
 * The 83.5% form is the same without mask/id: (unsigned char)arg == g_3d33d0[i] and
 * (unsigned short)arg & g_3d33b8[i] (as saved in commit cab6938e7).
 */


void FUN_0033c460(int arg)
{
    int i;
    unsigned char *p;
    int mask;
    int id;

    g_1dde890 = 0;
    g_1dde891 = 0;
    mask = arg & 0xffff;
    id = arg & 0xff;
    g_1dde892 = 0;
    g_1dde893 = 0;
    g_1dde894 = 0;
    g_1dde895 = 0;
    for (i = 0; i < 8; i++) {
        if (id == g_3d33d2[i]) {
            g_1dde890 = i + 1;
        }
    }
    p = &g_1dde891;
    for (i = 0; i < 7; i++) {
        if (mask & g_3d33b8[i]) {
            *p++ = i;
        }
    }
}
