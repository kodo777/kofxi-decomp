/* NON-MATCHING best attempt: best 94.2%: first slti uses at (ours v0), conditional r=1 compiles to bne+nop instead of beql w/ daddiu in slot; tried long/long long/uchar r, u8 temp, bool materialization (worse), callee sig (u16,u8,u16)->u8 */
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
