/* NON-MATCHING best attempt: best 75.0% overall: row is 5 functions (0x34db50, 0x34dba0, 0x34dbf0, 0x34dcd0, 0x34dce0). 34dba0, 34dbf0 (needs 'if (g_1ddfe50 > 2) {if(a&&b) autoMatchInit else dce0} else dcd0'), 34dcd0 match 100%. 34db50 (57%): target keeps &g_1dedddc0 in s0 across the call (sp-0x20, sq s0), ours folds the symbol+offset into lui/addiu; char* local and struct pointer both fold. 34dce0 (75%): target has a3=0 (daddu a3,zero,zero) feeding addu a0,a3,a0 in the packed word ((0+bea.aa)<<8)+v ... and sw zero 0x24/0x28 sequencing differ; v is uchar from ternary. func_00346F30 must be referenced under that name (a tsv row for it does not take). */
#include "symbols.h"
extern void FUN_00127120(char *d, char *s, int n);
extern void FUN_002099d0(void (*fn)(void));
extern int g_3d40a0;
struct S1deddc0 { int a; int b; int c; char name[0x40]; int v; };
extern struct S1deddc0 g_1dedddc0;
extern char g_3d4420[];
extern int g_3d4520;
extern char g_405200[], s_4050c0[];
extern char s_9e9550[];
extern char g_1ddff88[];
extern int g_1ddead0;
extern int g_1ddfe50;
extern char g_1de21d0[];
extern void func_00346F30(void);
extern void FUN_0034dba0(void);
extern void FUN_0034dbf0(void);
extern void FUN_0034dcd0(void);
extern void FUN_0034dce0(void);
extern void net_autoMatchInit(void);

/* FUN_0034db50 0x34DB50 */
void FUN_0034db50(void)
{
    struct S1deddc0 *p = &g_1dedddc0;
    FUN_00129f70(g_3d4420, p->name);
    g_3d4520 = p->v;
    FUN_002099d0(FUN_0034dba0);
}

/* FUN_0034dba0 0x34DBA0 */
void FUN_0034dba0(void)
{
    g_9e9478 = 256;
    g_1ddeab8 = (int)g_1ddff88;
    g_1ddead0 = (int)g_3d4420;
    g_3d40a0 = (int)g_1de21d0;
    scene_setCurrentAndNext((int)func_00346F30, (SceneFn)FUN_0034dbf0);
}

struct S34dbf0 { int a; char b[32]; char c[12]; };

/* FUN_0034dbf0 0x34DBF0 */
void FUN_0034dbf0(void)
{
    struct S34dbf0 s;
    FUN_001272d8(&s, 0, 44);
    s.a = g_1dedd80;
    FUN_00127120(s.b, g_1dedda0, 32);
    FUN_00129f70(s.c, g_405200);
    FUN_0020fe58(g_1ddeab8, 0x1010, &s, 44);
    if (g_1ddfe50 > 2) {
        if (g_1dfbea9 != 0 && g_1dedd90 != 0) {
            net_setAwaitReplyNext((void *)net_autoMatchInit);
        } else {
            net_setAwaitReplyNext((void *)FUN_0034dce0);
        }
    } else {
        net_setAwaitReplyNext((void *)FUN_0034dcd0);
    }
}

/* FUN_0034dcd0 0x34DCD0 */
void FUN_0034dcd0(void)
{
    FUN_002099d0(net_requestRoomList);
}

/* FUN_0034dce0 0x34DCE0 */
void FUN_0034dce0(void)
{
    char buf[0x37c];
    unsigned char v;
    int n;
    v = g_1dedd90 == 0 ? g_9e94f0 : g_9e94f8;
    FUN_001272d8(buf, 0, 0x37c);
    n = 0;
    *(int *)buf = 1;
    *(int *)(buf + 4) = 0;
    g_1de4308 = g_1dfbea8;
    *(int *)(buf + 8) = 0;
    *(int *)(buf + 0xdc) = ((((n + g_1dfbeaa) << 8) + v << 8) + g_1dfbea9 << 8) + g_1dfbea8;
    FUN_00129f70(buf + 12, s_4050c0);
    FUN_00129f70(buf + 0x50, s_9e9550);
    FUN_0020fe58(g_1ddeab8, 0x1110, buf, 0x37c);
    net_setAwaitReplyNext((void *)net_createRoomReply);
}
