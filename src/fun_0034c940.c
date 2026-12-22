#include "symbols.h"

struct Ent34c940 {
    char pad0[0x10];
    char name[0x64];
};

extern struct Ent34c940 g_1dedddc0[];
extern unsigned short g_1dfbe92; /* 0x1DFBE92 */
extern void FUN_0034c750(int n, char *s);
extern void FUN_0034c9f0(void);

/* FUN_0034c940 0x34C940, 176 bytes */
void FUN_0034c940(void)
{
    int buf[4];
    int i;

    for (i = 0; i < 10; i++) {
        FUN_0034c750(i, g_1dedddc0[i].name);
    }
    buf[0] = g_1dedd80;
    buf[1] = 200;
    buf[2] = g_1dfbe92 * 20 + 10;
    buf[3] = 10;
    FUN_0020fe58(g_1ddeab8, 0x3530, buf, 16);
    net_setAwaitReplyNext(FUN_0034c9f0);
}
