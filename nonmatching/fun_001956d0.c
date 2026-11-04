/* NON-MATCHING best attempt: best 94.2%: retry2 findings: uchar flag + 'if(cond) r=1' gives target beql+daddiu s0 but adds andi s0,0xff before beqz (93.1%); unsigned int/long flag gives addiu + bne/nop; early 'if((u8)(a1-15)<14) return -1;' gives slti at (as target) but breaks bnezl threading (59%), '||' with the 0xC00 test worse (53%); untried: uchar flag tested via other form (return r?0:-1, goto), at-from-early-return combined with nested body */
#include "symbols.h"

extern unsigned int g_9bd170;
extern char *g_9bd188;
extern unsigned char FUN_00164b90(unsigned short a, unsigned char b, unsigned short c);

/* FUN_001956d0 0x1956D0, 160 bytes */
int FUN_001956d0(int a0, unsigned char a1)
{
    long long r = 0;
    unsigned char t;
    if (g_9bd170 & 0xC00) {
        return -1;
    }
    if ((unsigned char)(a1 - 15) >= 14) {
        char *p = g_9bd188;
        if (!(*(unsigned int *)(p + 0x490) & 0x2000)) {
            t = FUN_00164b90(*(unsigned short *)(p + 0xEA), *(unsigned char *)(p + 0xF7), *(unsigned short *)(p + 0xEC));
            r = (t & 0xF0) == 0x20;
            if (r != 0) {
                return 0;
            }
        }
    }
    return -1;
}
