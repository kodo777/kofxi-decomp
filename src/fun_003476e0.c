#include "symbols.h"
extern unsigned short g_1dfbe92;
extern unsigned short g_1dfbe94;
extern char *g_3d4060;
extern char s_3d4c60[];
extern char s_3d4e10[];
extern char s_3d5250[];
extern char s_3d5310[];
extern char s_3d51c0[];
extern char net_stageDrawTask[];
extern char s_3d4ad0[];
extern unsigned short g_3d4c58[];
typedef struct {
    char pad[0x220];
    unsigned short name[8];
} NameBuf;
/* FUN_00347aa0 0x347AA0, 816 bytes */
#pragma push
#pragma opt_unpromotetypes on
extern char g_3d4310[];
extern int g_3d4410;
struct SV { int a; int b[16]; int c; int d; int e[16]; int f; };
extern struct SV g_1dedddc0;
extern int g_1dfbe80;
extern char D_344000[];
extern char D_3d4aa0[];
extern int g_1dfbe84;
extern void FUN_0020e230(char *, int, int, int, int, int, int, int, int);
extern void net_startScreenEnter(void *);
extern void FUN_0014e3f0(int, int);
extern void FUN_00127120(void *, void *, int);
extern void *FUN_001272d8(void *, int, int);
extern void net_loadMessageFile(int, int, int);
extern void FUN_002099d0(void (*fn)(void));
extern unsigned short pad_readButtons(int, int, int);
extern unsigned char menu_moveCursorByTable(void *, int, int);
extern void net_startScreenExit(void *);
extern void net_setPendingScene(void *, void *);
void net_drawCharGrid(int a0);
void net_nameEntryDraw(void);
void net_nameEntryInit(void);
void FUN_00347aa0(void);
void net_serverSelectStoreAddr(void);
void net_serverDeleteConfirmInit(void);
void net_serverDeleteConfirmLoop(void);
void net_serverSelectQuitConfirmInit(void);
void net_serverSelectQuitConfirmLoop(void);
void net_serverSelectLoop(void);

/* net_drawCharGrid 0x3476E0, 240 bytes */
/* desc: Draws two 9 by 5 grids of consecutive glyph tiles for one character page of text entry. */
void net_drawCharGrid(int a0)
{
    int i, j, t;

    t = g_3d4c58[a0];

    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            FUN_0020da70(j * 32 + 208, i * 32 + 128, 128, 128, 128, t);
            t++;
        }
    }
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            FUN_0020da70(j * 32 + 400, i * 32 + 128, 128, 128, 128, t);
            t++;
        }
    }
}
/* net_nameEntryDraw 0x3477D0, 608 bytes */
/* desc: Per-frame draw of the text entry screen with cursor, typed string and character grid. */
void net_nameEntryDraw(void)
{
    unsigned short a = g_1dfbe90;
    unsigned short b = g_1dfbe92;
    unsigned short c = g_1dfbe94;
    int i, d, e;
    unsigned short x, y;

    FUN_0020a460();
    FUN_0020e310(s_3d4c60, s_3d4e10);
    e = (c << 5) + 296;
    FUN_0020e230(s_3d4c60, 27, e, 64, 0, 0, 4, 0, 128);
    FUN_0020e230(s_3d4c60, 28, e, 64, 0, 0, 4, 0, 128);
    i = b;
    if (i < 90) {
        if (i < 45) {
            x = (i % 5) * 32 + 200;
            y = (i / 5) * 32 + 128;
        } else {
            x = (i % 5) * 32 + 392;
            y = ((i - 45) / 5) * 32 + 128;
        }
        FUN_0020e230(s_3d4c60, 29, x, y, 0, 0, 5, 0, 128);
        FUN_0020e230(s_3d4c60, 30, x, y, 0, 0, 5, 0, 128);
    } else {
        d = i - 90;
        FUN_0020e910(d, s_3d4c60, s_3d5250);
        FUN_0020e910(d, s_3d4c60, s_3d5310);
    }
    FUN_0020a660(4, 0);
    FUN_0020db00(304, 64, g_3d4060 + 544);
    FUN_0020a660(5, 0);
    net_drawCharGrid(a);
    FUN_0020e310(s_3d4c60, s_3d51c0);
}
/* desc: Creates the text entry draw task, clears the cursor state and input buffer and enters the screen. */
void net_nameEntryInit(void)
{
    task_setOrCreate(net_stageDrawTask, 0);
    task_setOrCreate(net_nameEntryDraw, 1);
    g_1dfbe90 = 0;
    g_1dfbe92 = 0;
    g_1dfbe94 = 0;
    FUN_001272d8(g_3d4060 + 0x220, 0xFF, 0x20);
    net_startScreenEnter(FUN_00347aa0);
}
void FUN_00347aa0(void)
{
    unsigned short a = g_1dfbe90;
    unsigned short b = g_1dfbe92;
    unsigned short c = g_1dfbe94;
    unsigned short pad = pad_readButtons(3, 2, 0);
    unsigned short r;
    unsigned short s;
    unsigned int q;

    r = menu_moveCursorByTable(s_3d4ad0, b & 0xff, pad);
    s = r & 0xff;
    q = (unsigned short)pad;
    if (q & 0x2000) {
        unsigned short v = s;
        if (v != 96)
            FUN_0014e3f0(294, 0);
        else
            FUN_0014e3f0(318, 0);
        if (v < 90) {
            unsigned short t = g_3d4c58[a];
            NameBuf *nb = (NameBuf *)g_3d4060;
            nb->name[c] = v + t;
            if (c < 7)
                c++;
        } else {
            switch (v) {
            case 90:
            case 91:
            case 92:
                a = v - 90;
                break;
            case 93:
                FUN_001272d8(g_3d4060 + 0x220, 255, 32);
                c = 0;
                break;
            case 94:
                if (c)
                    c = c - 1;
                break;
            case 95:
                if (c < 7) {
                    NameBuf *nb = (NameBuf *)g_3d4060;
                    if (nb->name[c] != 0xffff)
                        c++;
                }
                break;
            case 96:
                net_startScreenExit(g_1dfbea0);
                break;
            case 97:
                if (*(unsigned short *)(g_3d4060 + 0x220) == 0xffff)
                    net_startScreenExit(g_1dfbea0);
                else
                    net_startScreenExit((SceneFn)g_1dfbe9c);
                break;
            }
        }
    } else if (q & 0x400) {
        FUN_0014e3f0(294, 0);
        a = (a == 0) ? 2 : a - 1;
    } else if (q & 0x800) {
        FUN_0014e3f0(294, 0);
        a = (a == 2) ? 0 : a + 1;
    } else if (q & 8) {
        if (*(unsigned short *)(g_3d4060 + 0x220) != 0xffff) {
            FUN_0014e3f0(294, 0);
            net_startScreenExit((SceneFn)g_1dfbe9c);
            return;
        } else {
            FUN_0014e3f0(318, 0);
        }
    } else if (q & 0x4000) {
        char *p;
        FUN_0014e3f0(318, 0);
        p = (char *)((char *)((c & 0xffff) * 2) + (int)g_3d4060);
        if (*(unsigned short *)(p + 0x220) != 0xffff)
            FUN_00127120(p + 0x220, g_3d4060 + ((c & 0xffff) + 1) * 2 + 0x220, 16);
        else if (c)
            c--;
    }
    g_1dfbe90 = a;
    g_1dfbe92 = s;
    g_1dfbe94 = c;
}
#pragma pop
/* net_serverSelectStoreAddr 0x347DD0, 96 bytes */
/* desc: Copies the server address and port from the reply packet and disconnects the current connection. */
void net_serverSelectStoreAddr(void)
{
    int *p;

    p = (int *)&g_1dedddc0 + 0x40 / 4 - 0x40 / 4;
    FUN_00129f70(g_3d4310, &p[0x40 / 4]);
    g_3d4410 = p[0x80 / 4];
    scene_setCurrentAndNext((int)net_closeSessionLoop, (SceneFn)net_lobbyConnectInit);
}
/* net_serverDeleteConfirmInit 0x347E30, 112 bytes */
/* desc: Saves the selection and opens the deletion prompt for a server list entry. */
void net_serverDeleteConfirmInit(void)
{
    int v = g_1de4378;
    g_1dfbe80 = v;
    g_1de4378 = 1;
    net_loadMessageFile(0x18, 1, v);
    task_setOrCreate(net_stageDrawTask, 0);
    task_setOrCreate(D_344000, 1);
    FUN_002099d0(net_serverDeleteConfirmLoop);
}
/* net_serverDeleteConfirmLoop 0x347EA0, 272 bytes */
/* desc: Yes/No loop that sends delete request 0x4230 for the entry or returns to the server list. */
void net_serverDeleteConfirmLoop(void)
{
    char buf[32];
    int pad;
    int s0;

    s0 = pad_readButtons(3, 0, 0);
    if (s0 & 0xa0) {
        FUN_0014e3f0(0x125, 0);
        g_1de4378 = (g_1de4378 != 0) ^ 1;
    }
    if (s0 & 0x2000) {
        if (g_1de4378 == 0) {
            FUN_0014e3f0(0x126, 0);
            s0 = g_1dfbe80;
            FUN_001272d8(buf, 0, 0x20);
            FUN_00127120(buf, g_3d4060 + (s0 - 5) * 0x60, 0x20);
            FUN_0020fe58(g_1ddeab8, 0x4230, buf, 0x20);
            net_setAwaitReplyNext(net_requestServerListKeepSel);
        } else {
            FUN_0014e3f0(0x13e, 0);
            FUN_002099d0(net_serverSelectReturn);
        }
    }
}
/* net_serverSelectQuitConfirmInit 0x347FB0, 112 bytes */
/* desc: Loads message 0x19, creates the menu/dialog tasks and installs net_serverSelectQuitConfirmLoop. */
void net_serverSelectQuitConfirmInit(void)
{
    int v = g_1de4378;
    g_1dfbe80 = v;
    g_1de4378 = 1;
    net_loadMessageFile(0x19, 1, v);
    task_setOrCreate(net_stageDrawTask, 0);
    task_setOrCreate(D_344000, 1);
    FUN_002099d0(net_serverSelectQuitConfirmLoop);
}
/* desc: Yes/no loop that either disconnects and leaves or returns to the server selection list. */
void net_serverSelectQuitConfirmLoop(void)
{
    unsigned int s = pad_readButtons(3, 0, 0) & 0xFFFF;
    if (s & 0xA0) {
        FUN_0014e3f0(0x125, 0);
        g_1de4378 = (g_1de4378 != 0) ^ 1;
    }
    if (s & 0x2000) {
        if (g_1de4378 == 0) {
            FUN_0014e3f0(0x126, 0);
            scene_setCurrentAndNext((int)net_closeSessionLoop, (SceneFn)net_shutdownTask);
        } else {
            FUN_0014e3f0(0x13E, 0);
            FUN_002099d0(net_serverSelectReturn);
        }
    }
}
/* desc: Handles the server selection list, including entering a server, password input, entry deletion prompt and quitting. */
void net_serverSelectLoop(void) {
    int pad;
    unsigned p2;
    pad = pad_readButtons(3, 2, 0) & 0xFFFF;
    g_1de4378 = menu_moveCursorByTable(D_3d4aa0, *(unsigned char *)&g_1de4378, pad);
    p2 = pad & 0xFFFF;
    if (p2 & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        net_startScreenExit(net_serverSelectQuitConfirmInit);
    }
    if (p2 & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        if (g_1de4378 < 5) {
            if (g_3d4060[g_1de4378 * 0x60] != 0x48) {
                g_1dfbe84 = 0;
                net_setPendingScene(net_sendNewServerEntry, net_serverSelectReturn);
                g_1dfbe80 = g_1de4378;
                net_startScreenExit(net_nameEntryInit);
            } else {
                net_startScreenExit(net_sendServerEnterRequest);
            }
        } else if (g_1de4378 < 10) {
            if (g_3d4060[g_1de4378 * 0x60 - 0x1e0] == 0x48) {
                net_startScreenExit(net_serverDeleteConfirmInit);
            }
        } else {
            net_startScreenExit(net_serverSelectQuitConfirmInit);
        }
    }
}
