/* NON-MATCHING best attempt: best 99.8%: goto-fail form with 'switch (t & 0xF0) { case 0x20: r = 1; break; }' instead of if((t&0xF0)==0x20) r=1 gives the beql+daddiu s0 flag (95.8 -> 99.8%); only left: slti v0,v0,14/bnezl v0 vs target slti at/bnezl at for the a1 test. Tried for that: 'return -1' (worse, reorders), switch a1 cases 15..28 (worse), '!(x>=14)' (same 99.8). int r loses beql. untried: a1 test via temp, int/signed a1 param, a1 test placed in the switch form, permuter */
#include "symbols.h"

extern unsigned int g_9bd170;
extern char *g_9bd188;
extern unsigned char FUN_00164b90(unsigned short a, unsigned char b, unsigned short c);

/* FUN_001956d0 0x1956D0, 160 bytes */
int FUN_001956d0(int a0, unsigned char a1)
{
    unsigned char r = 0;
    unsigned char t;
    if (g_9bd170 & 0xC00) {
        return -1;
    }
    if (!((unsigned char)(a1 - 15) >= 14)) {
        goto fail;
    }
    {
        char *p = g_9bd188;
        if (*(unsigned int *)(p + 0x490) & 0x2000) {
            goto fail;
        }
        t = FUN_00164b90(*(unsigned short *)(p + 0xEA), *(unsigned char *)(p + 0xF7), *(unsigned short *)(p + 0xEC));
        switch (t & 0xF0) {
        case 0x20:
            r = 1;
            break;
        }
        if (r) {
            return 0;
        }
    }
fail:
    return -1;
}
