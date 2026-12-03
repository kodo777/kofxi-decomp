#include "symbols.h"
extern void FUN_002ec430(void);
extern void FUN_002edb98(int a);
extern int FUN_002edbd8(void);
extern void FUN_002edbe8(int a);
extern void FUN_0010f948(void *a, int b);
extern void FUN_0020d6c0(unsigned short *dst, unsigned short *src);
extern void FUN_002099d0(void *a);

extern char s_9e94d0[];
extern char s_9e94b0[];
extern char s_9e9530[];
extern char D_9e9570[];
extern char D_9e94d4[];
extern char D_9e94b4[];
extern char D_4054a8[];
extern char D_4054b8[];
extern char D_4054c0[];

/* net_battleStartInit 0x351A40, 368 bytes */
/* desc: sets up the random seed and on-screen win count strings, then waits for both peers to be ready */
void net_battleStartInit(void)
{
    g_1dfbe90 = 0;
    g_9e9488 = (g_9e9490 != 0) ^ 1;
    FUN_002edbe8(0x1C20);
    FUN_0010f948(D_4054a8, FUN_002edbd8());
    FUN_002edb98(2);
    net_loadBbmCharData();
    FUN_0020d6c0((unsigned short *)s_9e9530, (unsigned short *)D_9e9570);
    if (g_1dedd90 != 0) {
        FUN_0020d6c0((unsigned short *)s_9e94d0, (unsigned short *)D_4054b8);
        FUN_0020d850((short *)D_9e94d4, g_9e94f8);
        FUN_0020d6c0((unsigned short *)s_9e94b0, (unsigned short *)D_4054b8);
        FUN_0020d850((short *)D_9e94b4, g_9e9500);
    } else {
        FUN_0020d6c0((unsigned short *)s_9e94d0, (unsigned short *)D_4054c0);
        if (g_9e94f0 > 0 && g_9e94f0 < 100) {
            FUN_0020d850((short *)D_9e94d4, g_9e94f0);
        }
        FUN_0020d6c0((unsigned short *)s_9e94b0, (unsigned short *)D_4054c0);
        if (g_9e9500 > 0 && g_9e9500 < 100) {
            FUN_0020d850((short *)D_9e94b4, g_9e9500);
        }
    }
    FUN_002ec430();
    FUN_002099d0((void *)net_battleStartWaitLoop);
}
