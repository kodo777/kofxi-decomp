/* NON-MATCHING best attempt: best 95.8%: goto-fail form (uchar r=0 at top; a1 test and 0x2000 test 'goto fail'; if((t&0xF0)==0x20) r=1; if(r) return 0; fail: return -1) keeps s0 flag with no andi; left: slti v0 vs target slti at, and bne/nop+addiu s0 vs target beql+daddiu s0. 'return -1' for the a1 test gives slti at but unthreaded beqz at/b (60.9%); long long r gives addiu not daddiu (59%). untried: other flag types (signed char/int) in goto form, a1 test as '!(x>=14)' or with a temp */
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
    if ((unsigned char)(a1 - 15) < 14) {
        goto fail;
    }
    {
        char *p = g_9bd188;
        if (*(unsigned int *)(p + 0x490) & 0x2000) {
            goto fail;
        }
        t = FUN_00164b90(*(unsigned short *)(p + 0xEA), *(unsigned char *)(p + 0xF7), *(unsigned short *)(p + 0xEC));
        if ((t & 0xF0) == 0x20) {
            r = 1;
        }
        if (r) {
            return 0;
        }
    }
fail:
    return -1;
}
