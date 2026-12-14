#include "symbols.h"
#include "ee_hw.h"
void FUN_0020cde0(int);

extern char g_1c0a3f0[];
#define g_1c0a490p (*(__int128 **)&g_1c0a490)
void FUN_001017f0(void *, void *);
void FUN_00101150(int, int);

/* FUN_0020d030 0x20D030, 256 bytes */
void FUN_0020d030(int arg)
{
    __int128 *p;
    char *s0 = g_9eb7d8 + 0x46400;
    FUN_00101150(0, 0);
    FUN_001014c8(g_1c0a3f0, 13440, 4, 19, 0, 0, 128, 128);
    FUN_0010cee0(0);
    FUN_001017f0(g_1c0a3f0, s0);
    FUN_0020c0f0();
    FUN_0020cde0(arg);
    p = g_1c0a490p;
    *p = 0;
    *(int *)p = 0x1000000A;
    p = g_1c0a490p;
    p[11] = 0;
    *(int *)&p[11] = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, g_1c0a490p);
    while (EE_HW_R32(D2_CHCR) & 0x100)
        ;
}
