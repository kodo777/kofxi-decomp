#include "symbols.h"

extern unsigned char g_9bdb51[];
extern void FUN_00350dc0(void);
extern int FUN_002ed2f0(unsigned char *, int, int *, unsigned char *);

/* FUN_00351300 0x351300, 144 bytes */
int FUN_00351300(void)
{
    unsigned char sp1F;
    unsigned char buf[4];
    int sp14;

    FUN_00350dc0();
    if (FUN_002ed2f0(buf, 4, &sp14, &sp1F) != 0 && sp1F != g_9e9490) {
        g_9bdb51[g_9e9488 * 0x248] = buf[0];
        return 1;
    }
    return 0;
}
