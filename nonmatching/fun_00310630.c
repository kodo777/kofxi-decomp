/* NON-MATCHING best attempt: best 78.9%: loop/regs (s0=i,s1=q,s2=p) match; remaining diff is scheduling: target has beql+ld ra delay slot, trailing nop after loop bnez, lui of g_9bdb55 placed after the a0*0x248 chain (ours hoists lui, and lui g_sides placement differs). Tried nested vs early-return, for vs do-while, off local vs inline, decl orders. */
#include "symbols.h"

extern void FUN_00357f30(int a);

/* FUN_00310630 0x310630, 176 bytes */
void FUN_00310630(int arg0)
{
    unsigned char *p;
    unsigned char *q;
    int i;

    if (g_sceneId != 0x102 && g_gameMode != 7) {
        if (g_9bdb55[arg0 * 0x248] > 0) {
            i = 0;
            p = (unsigned char *)g_sides + arg0 * 0x248;
            q = p + 5;
            do {
                FUN_00357f30(p[0x14d]);
                i++;
                p += 0x20;
            } while (i < *q);
        }
    }
}
