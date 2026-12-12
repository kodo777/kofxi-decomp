/* NON-MATCHING best attempt: best 93.4%: (phase 2026-12-11, 3 tries) t=flags|0x100 before/after n with opt_propagation off: 93.4%, the ori 0x100 still sinks next to ori 0x200 (ours: a fresh vreg ori v0,a3 after the sh; target in-place ori t0,t0 right after the lw). Adding opt_common_subs off gives exactly the target's in-place ori a3,a3,0x100 right after the lw, but then step is reloaded for n/case1 (78.2%); caching step in a local s for the switch (87.4%) adds andi 0xff and beql. Rule part broken: not the scheduler order (heights tie, statement order kept) but the value numbering: target's flags|0x100 is the same virtual register as the loaded flags (in-place, as with common_subs off), so its ori is ready right after the lw and goes first by source order; ours copies into a new vreg that only the 0x200 ori uses. Next: opt_common_subs off plus a way to keep step's switch value without the andi (int s, or switch on g_challenge.step with s only for n) */
#include "symbols.h"
#include "challenge.h"
#include "scene.h"

extern int side_judgeMatchWinner(void);
extern unsigned char g_3d986b;

/* FUN_00356000 0x356000, 400 bytes */
#pragma push
#pragma opt_propagation off
int FUN_00356000(void)
{
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        {
            unsigned char n = (*(unsigned char *)&g_challenge.step) + 1;
            g_challenge.flags |= 0x100;
            g_challenge.b2c = g_3d986b;
            g_challenge.h3a = -1;
            g_challenge.flags |= 0x200;
            (*(unsigned char *)&g_challenge.step) = n;
        }
        break;
    case 1:
        g_challenge.b08 = 1;
        (*(float *)&g_challenge.w04) = 600.0f;
        g_challenge.b0a = 12;
        g_challenge.flags |= 0x100;
        (*(unsigned char *)&g_challenge.step) += 1;
        break;
    case 2:
        if (g_9e9738 == 0) {
            if (g_sceneId == 0x303) {
                float f = *(float *)&g_challenge.w04 - 0.016666668f;
                *(float *)&g_challenge.w04 = f;
                if (f < 0.0f) {
                    *(float *)&g_challenge.w04 = 0.0f;
                    return 2;
                }
            }
            if (g_1d4d918 & 0x80) {
                if (g_9e9720 == side_judgeMatchWinner()) {
                    if (--g_challenge.b0a == 0) {
                        g_challenge.h32 = 0x80;
                        return 1;
                    }
                    return 0;
                }
                return 2;
            }
        }
        break;
    }
    return 0;
}
#pragma pop

/* challenge_judgeExtendComboEitherMark 0x3561A0, 704 bytes */
