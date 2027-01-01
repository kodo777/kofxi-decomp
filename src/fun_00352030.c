#include "symbols.h"
#include "ee_hw.h"
extern char s_3d9660[];
extern char s_3d9678[];
extern char s_3d9688[];
extern char s_405528[];
extern unsigned char g_9e95d0;
extern char s_3d96a0[];
extern char s_3d96c0[];
extern char s_3d96e0[];
extern void FUN_0010fec8(void);
extern int FUN_00114a18(char *a, int b, int c, int d, int e, int f);
extern void FUN_00117510(char *a, int b, char *c);
extern void FUN_0011cd60(void);
extern void FUN_002099d0(void (*fn)(void));
void net_bootNtguiExit(void);
void net_bootNf25Init(void);
void net_bootNf25DelayLoop(void);
void net_bootNf25Exit(void);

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
/* net_bootNf25Init 0x3520f0, 48 bytes */
/* desc: starts the delay before launching NF25_CD.ELF */
void net_bootNf25Init(void)
{
    net_setBootDelay();
    FUN_002099d0(net_bootNf25DelayLoop);
}
/* net_bootNf25DelayLoop 0x352120, 48 bytes */
/* desc: waits out the delay before launching NF25_CD.ELF */
void net_bootNf25DelayLoop(void)
{
    if (net_tickBootDelay() != 0) {
        FUN_002099d0(net_bootNf25Exit);
    }
}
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
