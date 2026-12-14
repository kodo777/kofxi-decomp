#include "symbols.h"
#include "ee_hw.h"
extern void FUN_0010fec8(void);
extern int FUN_00114a18(char *a, int b, int c, int d, int e, int f);
extern void FUN_00117510(char *a, int b, char *c);
extern void FUN_0011cd60(void);

extern char s_3d96a0[];
extern char s_3d96c0[];
extern char s_3d96e0[];
extern char s_405528[];
extern unsigned char g_9e95d0;

/* net_bootNf25Exit 0x352150, 192 bytes */
/* desc: shuts down and executes cdrom0:\NF25_CD.ELF */
void net_bootNf25Exit(void)
{
    while (EE_HW_R32(D2_CHCR) & 0x100) {
    }
    snd_shutdown();
    FUN_0011cd60();
    do {
    } while (FUN_00114a18(s_405528, 0x4402, 0, 0, 0, 0) < 0);
    FUN_0010fec8();
    if (g_9e95d0 != 0) {
        FUN_00117510(s_3d96a0, 5, s_3d96e0);
    } else {
        FUN_00117510(s_3d96a0, 5, s_3d96c0);
    }
}
