/* NON-MATCHING best attempt: 96.3%: only case 6/14 block differs (g_92f364 &= 0xfb): target reloads g_92f364 before sb g_92f35a=3 and does andi later; CW CSEs it with the |=4 value in a0 unless read via volatile, and volatile temp then schedules sb 35a after the load/andi. Inner switch on FUN_00342e60 matches when cases are written ascending (CW reverses chain). jump table via --rodata 0x3dc4a0-0x3dc4e0 ok. */
#include "symbols.h"

extern unsigned char g_9bda98;
extern unsigned char g_9bdaa0;
extern unsigned char g_92f338;
extern unsigned char g_9bda08;
extern unsigned char g_9bd9f8;
extern int           g_9bda10;
extern unsigned char g_92f364;
extern unsigned char g_92f35a;
extern unsigned char g_92f35b;
extern unsigned char g_92f35c;
extern unsigned char g_92f35d;
extern unsigned char g_9cb270;
extern unsigned char g_9cb273;
extern unsigned char g_9cb274;

extern void FUN_001a0d40(void);
extern void FUN_001a0cc0(void);
extern void FUN_001507e0(void);
extern void FUN_00130980(int);
extern void FUN_00130840(int);
extern void FUN_0031e7f0(int, int, int);
extern int  FUN_00342e60(void);
extern void FUN_00130e30(int);

void scene_ModeSetup(int p)
{
    FUN_001a0d40();
    FUN_001a0cc0();
    g_9bda98 = 0;
    g_9bdaa0 = 2;
    g_92f338 = 0;
    g_9bda08 = 0;
    g_9bd9f8 = 0;
    g_9bda10 = 0;
    g_92f364 |= 4;
    switch (g_gameMode) {
    case 0:
    case 1:
        g_92f35a = 0;
        g_92f35b = g_9cb270;
        g_92f35c = g_9cb273;
        break;
    case 8:
        g_92f35a = 0;
        g_92f35b = g_9cb270;
        g_92f35c = g_9cb273;
        break;
    case 2:
    case 3:
        g_92f35a = 1;
        g_92f35b = g_9cb270;
        g_92f35d = g_9cb274;
        g_92f35c = g_9cb273;
        break;
    case 4:
    case 5:
        g_92f35a = 2;
        g_92f35b = g_9cb270;
        g_92f35c = g_9cb273;
        break;
    case 6:
    case 14:
        {
            unsigned char t = *(volatile unsigned char *)&g_92f364;
            g_92f35a = 3;
            g_92f364 = t & 0xfb;
        }
        g_92f35b = g_9cb270;
        g_92f35c = 0;
        break;
    case 13:
        switch (FUN_00342e60()) {
        case 0:
        case 1:
            g_92f35a = 0;
            g_92f35b = 1;
            g_92f35c = 1;
            break;
        case 2:
            g_92f35a = 0;
            g_92f35b = 0;
            g_92f35c = 1;
            break;
        case 3:
            g_92f35a = 2;
            g_92f35b = 0;
            g_92f35c = 1;
            break;
        case 4:
            g_92f35a = 1;
            g_92f35b = 0;
            g_92f35d = 1;
            g_92f35c = 1;
            break;
        }
        break;
    }
    FUN_001507e0();
    FUN_00130980(0);
    FUN_00130840(1);
    FUN_0031e7f0(0, 0, 0);
    setSceneId(0x300);
    scene_change(FUN_00130e30, p);
}
