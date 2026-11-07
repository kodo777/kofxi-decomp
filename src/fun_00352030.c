#include "symbols.h"

extern char s_3d9660[];
extern char s_3d9678[];
extern char s_3d9688[];
extern char s_405528[];
extern unsigned char g_9e95d0;
extern void FUN_0014ac80(void);
extern void FUN_0011cd60(void);
extern int FUN_00114a18(char *a, int b, int c, int d, int e, int f);
extern void FUN_0010fec8(void);
extern void FUN_00117510(char *a, int b, char *c);

/* FUN_00352030 0x352030, 192 bytes */
void FUN_00352030(void)
{
    while (g_1000a000 & 0x100) {
    }
    FUN_0014ac80();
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
