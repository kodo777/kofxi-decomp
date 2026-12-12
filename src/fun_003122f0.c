#include "symbols.h"
#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()
extern char g_3c08e0[];
extern char g_3c08f0[];
typedef struct { int a; char *b; int c; char *d; int e; } Args;
typedef struct { int a, b, c, d; } Ev;
extern Ev g_1da29d0;
extern Ev g_1da29c0;
extern int g_1da29d4;
extern int g_1da29d8;
extern int g_1da29dc;
extern volatile unsigned short g_1dfbe92;
extern int FUN_002736d8(Args *p, int a, int b, int c, int d);
extern void FUN_002099d0(void (*fn)(void));
extern int FUN_002741e8(void);
extern void FUN_0011c188(int);
extern int FUN_00127088(Ev *a, Ev *b, int n);
extern void FUN_00127120(Ev *a, Ev *b, int n);
extern void FUN_0010f948(char *fmt, ...);
int FUN_00273a80();
void FUN_00347280();
extern void FUN_00273d78(void);
extern int FUN_00273e90(int *p);
extern void FUN_0014e3f0(int, int);
extern int pad_readButtons(int, int, int);
void net_authInitLibrary(void);
void net_authScreenTask(void);
void func_00312370(void);
void net_authErrorScreenTask(void);
void net_authStart(void);
void net_authBootInit(void);
void net_authStatusLoop(void);
void net_authShutdownExit(void);
void net_authEnterError(int a, int b);
void net_authErrorInit(void);
void net_authErrorShutdownWait(void);
void net_authErrorDelayLoop(void);
void net_authErrorConfirmLoop(void);
void net_authRetryPromptLoop(void);

/* net_authInitLibrary 0x3122F0, 112 bytes */
/* desc: Fills a parameter block and initialises the online authentication library, faulting on failure. */
void net_authInitLibrary(void)
{
    Args s;
    s.a = 1;
    s.d = g_3c08f0;
    s.e = 0x10000;
    s.b = g_3c08e0;
    s.c = 8;
    if (FUN_002736d8(&s, 0x23, 0, 0, 0) != 0) {
        ((Unal *)0)->v = 1;
    }
}
/* net_authScreenTask 0x312360, 64 bytes */
/* desc: Task that raises the screen's base display flag every frame. */
void net_authScreenTask(void)
{
    FUN_0020a3c0();
}

void func_00312370(void)
{
    FUN_0020a3c0();
    FUN_0020a420(g_1de4378);
}
/* net_authErrorScreenTask 0x3123A0, 48 bytes */
/* desc: Task that raises the base display flag plus the one used with the error code message. */
void net_authErrorScreenTask(void)
{
    FUN_0020a3c0();
    FUN_0020a400();
}
/* net_authStart 0x3123D0, 64 bytes */
/* desc: Loads the first screen, creates its display task and switches to the authentication init state. */
void net_authStart(void)
{
    net_loadDnasMessageData(1);
    task_setOrCreate(net_authScreenTask, 1);
    FUN_002099d0(net_authBootInit);
}
/* net_authBootInit 0x312410, 128 bytes */
/* desc: Initialises the auth library, clears its buffers and enters net_authStatusLoop. */
void net_authBootInit(void)
{
    net_authInitLibrary();
    FUN_0011c188(0);
    if (FUN_002741e8() != 0) {
        *(int *)1 = 1;
    }
    FUN_001272d8(&g_1da29d0, 0, 16);
    FUN_001272d8(&g_1da29c0, 0, 16);
    FUN_002099d0(net_authStatusLoop);
    net_authStatusLoop();
}
/* net_authStatusLoop 0x312490, 272 bytes */
/* desc: Polls the authentication status, logs code, sub_code and progress changes, and branches on success, error or timeout. */
void net_authStatusLoop(void)
{
    g_1da29dc = 0;
    if (FUN_00273e90((int *)&g_1da29d0) != 0) {
        ((Unal *)0)->v = 1;
    }
    if (FUN_00127088(&g_1da29c0, &g_1da29d0, 16) != 0) {
        FUN_0010f948("code: %d, sub_code: %d, progress: %d\n", g_1da29d0.a, g_1da29d4, g_1da29d8);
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
/* net_authShutdownExit 0x3125A0, 48 bytes */
/* desc: Shuts down the authentication library and moves on to the following state. */
void net_authShutdownExit(void)
{
    FUN_00273a80();
    FUN_002099d0(FUN_00347280);
}
/* net_authEnterError 0x3125D0, 96 bytes */
/* desc: Records the error number, formatting the sub code message for error 10, and switches to the error state. */
void net_authEnterError(int a, int b)
{
    if (a == 10) {
        FUN_0020eb80(b);
        g_1dfbe90 = -b;
    } else {
        g_1dfbe90 = 0;
    }
    FUN_002099d0(net_authErrorInit);
}
/* net_authErrorInit 0x312630, 176 bytes */
/* desc: Loads the error screen, creates its display task and shuts down the library before the delay state. */
void net_authErrorInit(void)
{
    net_resetLinkCheck();
    net_loadDnasMessageData(g_1dfbe90);
    if (g_1dfbe90 != 0) {
        task_setOrCreate(net_authErrorScreenTask, 1);
    } else {
        task_setOrCreate(net_authScreenTask, 1);
    }
    if (FUN_00273a80() == -3) {
        FUN_00273d78();
        FUN_002099d0(net_authErrorShutdownWait);
        return;
    }
    g_1dfbe92 = 30;
    FUN_002099d0(net_authErrorDelayLoop);
}
/* net_authErrorShutdownWait 0x3126E0, 96 bytes */
/* desc: Waits for the authentication status to allow a second shutdown call, then starts the delay state. */
void net_authErrorShutdownWait(void)
{
    g_1da29dc = 0;
    FUN_00273e90((int *)&g_1da29d0);
    if (g_1da29d0.a == 2) {
        FUN_00273a80(2);
        g_1dfbe92 = 30;
        FUN_002099d0(net_authErrorDelayLoop);
    }
}
/* net_authErrorDelayLoop 0x312740, 80 bytes */
/* desc: Counts down a short delay before the error screen accepts input. */
void net_authErrorDelayLoop(void)
{
    g_1dfbe92 = g_1dfbe92 - 1;
    if (g_1dfbe92 == 0) {
        FUN_002099d0(net_authErrorConfirmLoop);
    }
}
/* net_authErrorConfirmLoop 0x312790, 144 bytes */
/* desc: Waits for confirm on the authentication error screen, then leaves or shows a Yes/No prompt. */
void net_authErrorConfirmLoop(void)
{
    if (pad_readButtons(3, 0, 0x2000) != 0) {
        FUN_0014e3f0(0x126, 0);
        if (net_isLinkLost() != 0) {
            FUN_002099d0(net_linkLostErrorInit);
        } else {
            net_loadDnasMessageData(2);
            g_1de4378 = 1;
            task_setOrCreate(func_00312370, 1);
            FUN_002099d0(net_authRetryPromptLoop);
        }
    }
}
/* net_authRetryPromptLoop 0x312820, 176 bytes */
/* desc: Yes/No prompt after an authentication error that either restarts authentication or leaves. */
void net_authRetryPromptLoop(void)
{
    int v = (short)pad_readButtons(3, 0, 0);
    if (v & 0xa0) {
        FUN_0014e3f0(0x125, 0);
        g_1de4378 = !!g_1de4378 ^ 1;
    } else if (v & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        if (g_1de4378 != 0) {
            FUN_002099d0((void *)FUN_003464b0);
        } else {
            FUN_002099d0((void *)net_authStart);
        }
    }
}
