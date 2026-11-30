#include "symbols.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

typedef struct { int a, b, c, d; } Ev;

extern Ev g_1da29d0;
extern Ev g_1da29c0;
extern int g_1da29d4;
extern int g_1da29d8;
extern int g_1da29dc;
extern int FUN_00273e90(Ev *p);
extern int FUN_00127088(Ev *a, Ev *b, int n);
extern void FUN_00127120(Ev *a, Ev *b, int n);
extern void FUN_0010f948(char *fmt, ...);
extern void FUN_002099d0(void (*fn)(void));
extern char s_403780[];

/* net_authStatusLoop 0x312490, 272 bytes */
/* desc: Polls the authentication status, logs code, sub_code and progress changes, and branches on success, error or timeout. */
void net_authStatusLoop(void)
{
    g_1da29dc = 0;
    if (FUN_00273e90(&g_1da29d0) != 0) {
        ((Unal *)0)->v = 1;
    }
    if (FUN_00127088(&g_1da29c0, &g_1da29d0, 16) != 0) {
        FUN_0010f948(s_403780, g_1da29d0.a, g_1da29d4, g_1da29d8);
        FUN_00127120(&g_1da29c0, &g_1da29d0, 16);
    }
    switch (g_1da29d0.a) {
    case 5:
        FUN_002099d0(net_authShutdownExit);
        break;
    case 6:
    case 7:
        net_authEnterError(10, g_1da29d4);
        break;
    }
    if (net_checkLinkTimeout() < 0) {
        net_authEnterError(16, 0);
    }
}
