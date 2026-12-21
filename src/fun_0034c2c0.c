#include "symbols.h"
extern unsigned short g_1dfbe92;
/* 0x1DFBE92 */
extern unsigned char s_405230[];
/* 0x405230 */
struct Ent34c450 {
    char pad0[0x10];
    char name[0x64];
};
extern struct Ent34c450 g_1dedddc0[];
extern void FUN_0034bde0(int n, char *s);
extern void FUN_0034bc30(int n, char *s);
extern void FUN_0034c450(void);
void FUN_0034c2c0(void);
void FUN_0034c350(void);

/* FUN_0034c2c0 0x34C2C0, 144 bytes */
void FUN_0034c2c0(void)
{
    int buf[4];
    clearBuf_1de4380();
    buf[0] = g_1dedd80;
    buf[1] = s_405230[g_1dfbe90];
    buf[2] = g_1dfbe92 * 20;
    buf[3] = 10;
    FUN_0020fe58(g_1ddeab8, 0x3530, buf, 16);
    net_setAwaitReplyNext(FUN_0034c350);
}
/* FUN_0034c350 0x34C350, 256 bytes */
void FUN_0034c350(void)
{
    int buf[4];
    struct Ent34c450 *p = g_1dedddc0;
    int i;

    if (g_1dfbe90 == 1) {
        for (i = 0; i < 10; i++) {
            FUN_0034bde0(i, p[i].name);
        }
    } else {
        for (i = 0; i < 10; i++) {
            FUN_0034bc30(i, p[i].name);
        }
    }
    buf[0] = g_1dedd80;
    buf[1] = s_405230[g_1dfbe90];
    buf[2] = g_1dfbe92 * 20 + 10;
    buf[3] = 10;
    FUN_0020fe58(g_1ddeab8, 0x3530, buf, 16);
    net_setAwaitReplyNext(FUN_0034c450);
}
