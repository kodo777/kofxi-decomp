#include "symbols.h"

typedef struct { char pad[16]; unsigned char *p; } Task30;
extern int g_9bda38;
extern int g_9bda40;
extern unsigned char g_9bda50;
extern unsigned char g_415d20;
extern char s_403718[], s_403720[];
extern void FUN_0033ae30(void);
extern void FUN_003112f0(void);
extern void FUN_0012f960(void);
extern void FUN_0017db00(int);
extern void FUN_003532a0(void);
extern void FUN_0014e3f0(int, int);
extern void FUN_0014b8a0(int, int);
extern int FUN_003114d0(void);
extern void FUN_00191dd0(void);
extern void FUN_00191d00(void);
extern void FUN_003101b0(int);
extern Task30 *task_create(void (*fn)(void), char *name, int a, int b, int c);

/* FUN_0030ff20 0x30FF20, 656 bytes */
void FUN_0030ff20(int arg)
{
    FUN_0033ae30();
    FUN_003112f0();
    FUN_0012f960();
    FUN_0017db00(arg);
    FUN_003532a0();
    if (g_1d4d918 & 0x80) {
        g_1d4d918 |= 0x100;
    } else if (g_1d4d918 & 0x40000) {
        g_1d4d918 |= 0x10000;
        FUN_0014e3f0(0x127, 0);
    }
    if (g_1d4d918 & 0x100) {
        task_create(FUN_00191dd0, s_403718, 0x39, 3, 0)->p[1] = 0;
    } else if (g_1d4d918 & 0x10000) {
        task_create(FUN_00191d00, s_403720, 0x39, 3, 0)->p[1] = 0;
    }
    if (g_sceneId == 0x102) {
        if (--g_9bda38 <= 0) {
            side_setReady();
            scene_change(FUN_003101b0, arg);
            return;
        }
    }
    if (g_1d4d918 & 0x10100) {
        side_setReady();
        g_9bda50 = 3;
        switch (FUN_003114d0()) {
        case 0:
            g_sides[0].b06 = 1;
            g_sides[1].b06 = 0;
            g_9bda50 = 0;
            if (g_gameMode != 8) {
                g_415d20 = 1;
                FUN_0014b8a0(g_sides[0].member[g_sides[0].b03].m01, 0);
            }
            break;
        case 1:
            g_sides[0].b06 = 0;
            g_sides[1].b06 = 1;
            g_9bda50 = 1;
            if (g_gameMode != 8) {
                g_415d20 = 1;
                FUN_0014b8a0(g_sides[1].member[g_sides[1].b03].m01, 1);
            }
            break;
        default:
            g_sides[0].b06 = 0;
            g_sides[1].b06 = 0;
            g_9bda50 = 2;
            break;
        }
        g_9bda40 = 900;
        scene_change(FUN_003101b0, arg);
    }
}
