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
    char *p = (char *)&g_1dedddc0;
    FUN_00129f70(g_3d4420, p + 12);
    g_3d4520 = *(int *)(p + 0x4c);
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

typedef struct Pkt34dce0 {
    int a;
    int b;
    int c;
    char name[0x44];
    char s[0x8c];
    int v;
    char padE0[0x37c - 0xe0];
} Pkt34dce0;

/* FUN_0034dce0 0x34DCE0 */
void FUN_0034dce0(void)
{
    Pkt34dce0 pk;
    unsigned char v;
    int k;
    if (g_1dedd90 == 0) {
        v = g_9e94f0;
    } else {
        v = g_9e94f8;
    }
    FUN_001272d8(&pk, 0, 0x37c);
    k = 0;
    k += g_1dfbeaa;
    k <<= 8;
    k += v;
    k <<= 8;
    k += g_1dfbea9;
    k <<= 8;
    k += g_1dfbea8;
    pk.b = 0;
    pk.a = 1;
    g_1de4308 = g_1dfbea8;
    pk.c = 0;
    pk.v = k;
    FUN_00129f70(pk.name, s_4050c0);
    FUN_00129f70(pk.s, s_9e9550);
    FUN_0020fe58(g_1ddeab8, 0x1110, &pk, 0x37c);
    net_setAwaitReplyNext((void *)net_createRoomReply);
}
