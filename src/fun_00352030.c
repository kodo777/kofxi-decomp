#include "symbols.h"
#include "ee_hw.h"
extern void FUN_0010fec8(void);
extern int FUN_00114a18(char *a, int b, int c, int d, int e, int f);
extern void FUN_00117510(char *a, int b, char *c);
extern void FUN_0011cd60(void);

extern char s_3d9660[];
extern char s_3d9678[];
extern char s_3d9688[];
extern char s_405528[];
extern unsigned char g_9e95d0;

/* net_bootNtguiExit 0x352030, 192 bytes */
/* desc: shuts down and executes cdrom0:\NTGUI2.ELF */
void net_bootNtguiExit(void)
{
    while (EE_HW_R32(D2_CHCR) & 0x100) {
    }
    snd_shutdown();
    FUN_0011cd60();
    do {
    } while (FUN_00114a18(s_405528, 0x4402, 0, 0, 0, 0) < 0);
    FUN_0010fec8();
    if (g_9e95d0 != 0) {
        FUN_00117510(s_3d9660, 3, s_3d9688);
    } else {
        FUN_00117510(s_3d9660, 3, s_3d9678);
    }
}
