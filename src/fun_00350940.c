#include "symbols.h"
extern int FUN_0012a0f8(char *s);
extern int FUN_002245e8(int a);
extern void FUN_002ebe08(int a, char *b, int c, int d, char *e, int f, int g, int h);
extern void FUN_002f1618(int a);

extern void net_setAwaitReplyNext(void *cb);
extern void FUN_002099d0(void (*fn)(void));
extern int FUN_00221a58(int a);
extern int FUN_002eda40(int a, int b);
extern void FUN_0010f948(char *s, int v);

extern int g_1ddead0;
extern int g_3d40a0;
extern int g_3d4310;
extern int g_1ddff04;
extern int g_1de1158;
extern int g_1de000c;
struct S4530 { char name[0x100]; int n; };
extern struct S4530 g_3d4530;
extern int g_1de3248;
extern int g_3d4630;
extern char s_1ddfe60[];
extern char s_1ddfe58[];
extern char g_3d4640[][32];
extern char s_405360[], s_405370[];
extern int g_1c0a020;
extern short g_1dfbe96;

/* net_roomEnterAwaitReply 0x350940, 8 bytes */
/* desc: After the reply to the 0x1210 packet, waits for one more reply before connecting onward. */
void net_roomEnterAwaitReply(void)
{
    net_setAwaitReplyNext((void *)FUN_00350950);
}

/* FUN_00350950 0x350950 */
void FUN_00350950(void)
{
    g_1ddeab8 = (int)&g_1ddff04;
    g_1ddead0 = (int)&g_3d4310;
    g_3d40a0 = (int)&g_1de1158;
    scene_setCurrentAndNext((int)net_closeSessionLoop, (SceneFn)FUN_003509a0);
}

/* FUN_003509a0 0x3509A0 */
void FUN_003509a0(void)
{
    g_1ddeab8 = (int)&g_1de000c;
    g_1ddead0 = (int)&g_3d4530;
    g_3d40a0 = (int)&g_1de3248;
    FUN_002099d0(FUN_003509e0);
}

/* FUN_003509e0 0x3509E0 */
void FUN_003509e0(void)
{
    int i;
    int n;
    char *p;
    if (FUN_00221a58(g_3d40a8) == 4) {
        FUN_0010f948(s_405360, FUN_002eda40((int)s_1ddfe60, (int)s_1ddfe58));
        FUN_0010f948(s_405370, FUN_002245e8(g_3d40a0));
        g_9e9478 = 0x1000000;
        FUN_002f1618((int)&g_1c0a020);
        i = g_9e9490;
        n = FUN_0012a0f8(g_3d4640[i]);
        FUN_002ebe08(g_3d40a0, g_3d4530.name, g_3d4530.n, (signed char)i,
                     g_3d4640[(unsigned char)i], n, 0, 9999);
        g_1dfbe96 = 1200;
        FUN_002099d0(net_roomEnterStatusLoop);
    }
}
