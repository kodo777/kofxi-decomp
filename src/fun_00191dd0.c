#include "symbols.h"
#include "../include/scene.h"

extern unsigned char g_9bda50;
extern unsigned int g_411d18;
extern char s_3de8c0[];
extern char *task_create(void *fn, char *name, int a, int b, int c);
extern void FUN_00192190(void);
extern int FUN_00323b40(int a, int b);

/* FUN_00191dd0 0x191DD0, 960 bytes */
void FUN_00191dd0(void *arg)
{
    unsigned char *p = *(unsigned char **)((char *)arg + 0x10);
    switch ((unsigned char)p[1]) {
    case 0:
        switch (g_9bda50) {
        case 0:
            switch (g_sides[0].b2b) {
            case 0: p[1] = 0x10; break;
            case 1: p[1] = 0x20; break;
            case 2: p[1] = 0x30; break;
            case 3: p[1] = 0x40; break;
            }
            break;
        case 1:
            switch (g_sides[1].b2b) {
            case 0: p[1] = 0x10; break;
            case 1: p[1] = 0x20; break;
            case 2: p[1] = 0x30; break;
            case 3: p[1] = 0x40; break;
            }
            break;
        case 2:
        case 3:
        default:
            p[1] = 0x50;
            break;
        }
        g_92f348 |= 0x20;
        g_sides[0].h12 |= 0x800;
        g_sides[1].h12 |= 0x800;
        g_411d18 |= 1;
        slots_resetGlobals();
        break;
    case 0x10:
        FUN_00323890(0x35, 1, 2);
        if (g_gameMode != 7) FUN_00323890(9, 1, 2);
        p[2] = 9;
        p[1] = 0x60;
        break;
    case 0x20:
        FUN_00323890(0x35, 1, 2);
        if (g_gameMode != 7) FUN_00323890(11, 1, 2);
        p[2] = 11;
        p[1] = 0x60;
        break;
    case 0x30:
        FUN_00323890(0x35, 1, 2);
        if (g_gameMode != 7) FUN_00323890(12, 1, 2);
        p[2] = 12;
        p[1] = 0x60;
        break;
    case 0x40:
        FUN_00323890(0x35, 1, 2);
        if (g_gameMode != 7) FUN_00323890(13, 1, 2);
        p[2] = 13;
        p[1] = 0x60;
        break;
    case 0x50:
        FUN_00323890(0x35, 1, 2);
        if (g_gameMode != 7) FUN_00323890(10, 1, 2);
        p[2] = 10;
        p[1] = 0x60;
        break;
    case 0x60:
        if (FUN_00323b40(p[2], 2)) {
            p[1] = 0x70;
            g_sides[0].h12 |= 0x1000;
            g_sides[1].h12 |= 0x1000;
            g_92f348 &= 0xffdf;
            g_411d18 &= ~1;
        }
        break;
    case 0x70:
        if (g_1d4d918 & 0x20000) {
            char *q = *(char **)(task_create(FUN_00192190, s_3de8c0, 0x39, 3, 0) + 0x10);
            q[1] = 0;
            g_1d4d918 |= 0x10;
            FUN_00155ca0(arg, q);
        }
        break;
    }
}
