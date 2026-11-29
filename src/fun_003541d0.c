#include "symbols.h"
#include "challenge.h"

typedef struct { char pad0[4]; unsigned short w4; char pad6[7]; unsigned char b13; } S3541d0;

/* scene_CharaSelectSetChallengeChara 0x3541D0, 224 bytes */
/* desc: For the challenge player's side, forces the cursor character according to the challenge flags. */
void scene_CharaSelectSetChallengeChara(unsigned char a, S3541d0 *p)
{
    if (a == g_9e9720) {
        unsigned int f = g_challenge.flags;
        if (f & 0x200) { p->w4 = 41; p->b13 = p->w4; }
        else if (f & 0x400) { p->w4 = 42; p->b13 = p->w4; }
        else if (f & 0x800) { p->w4 = 44; p->b13 = p->w4; }
        else if (f & 0x1000) { p->w4 = 45; p->b13 = p->w4; }
        else if (f & 0x100000) { p->w4 = 2; p->b13 = p->w4; }
        else if (f & 0x800000) { p->w4 = 16; p->b13 = p->w4; }
    }
}
