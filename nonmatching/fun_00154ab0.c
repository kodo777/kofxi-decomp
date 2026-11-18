/* NON-MATCHING best attempt: best 5.7%: all control flow/switches transcribed (4 jump tables, --rodata 0x3dd170 0x3dd244) but CW LICM hoists the repeated function-address constants (14 addrs) into s3-s8 + stack, giving a 0x120 frame vs target 0x40 with no hoists; extern-array addr trick and literal casts (ori vs addiu) did not stop it. Untried: restructure so addresses are not loop-invariant (e.g. split into helper/macro per scene), match jump-table case order */
#include "symbols.h"

extern unsigned char g_9bdaf8;
extern int g_9bda48;
extern signed char g_9bda08;
extern unsigned char g_9e9730;
extern char FUN_00163c10[], FUN_0017baa0[], FUN_001395b0[], FUN_00310dd0[];
extern char FUN_00130130[],FUN_00329560[], FUN_00329310[];
extern char FUN_0017b3d0[], FUN_0015dbf0[], FUN_00170ae0[], FUN_0017bca0[];
extern char FUN_003297d0[], FUN_00193980[];
extern char scene_TitleMenu[], scene_Id200[], scene_MainMenu_C[], scene_CntDemoB[];

#define VG (*(volatile unsigned char *)&g_9bdaf8)
#define SET(a) scene_setNext((SceneFn)(a))
#define SIDE_PICK() \
    if (r & 1) { SET(scene_TitleMenu); last = 1; } else { SET(scene_Id200); last = 2; }
#define GO(a) \
    if (g_9bd9d0 != 255) { FUN_001a0cf0(); FUN_00156380((int)(a)); }
#define GOH(a) \
    if (g_9bd9d0 != 255) { g_9bda48 = 0; FUN_001a0cf0(); FUN_00156380((int)(a)); }

/* FUN_00154ab0 0x154AB0, 3280 bytes */
void FUN_00154ab0(void)
{
    unsigned char i = 0;
    unsigned char last = 0;
    int r;
    int bit;
    int a2;

    for (; i < g_9bdaa0; i++) {
        r = FUN_001745f0(i);
        if (!r)
            continue;
        a2 = g_sceneId & 0xff00;
        if (g_gameMode == 14) {
            if ((unsigned short)a2 != 0x300)
                return;
            if (g_sceneId != 0x303)
                return;
            if (g_9bd9d0 == 255)
                return;
            if (!(g_1d4d918 & 4))
                return;
            if (g_1d4d918 & 0x20180)
                break;
            FUN_003054d0();
            return;
        }
        a2 = (unsigned short)a2;
        if (a2 == 0xff00)
            continue;
        if (a2 == 0x300) {
            if (g_gameMode == 6 && !(g_9bdb10 & (1 << i)))
                continue;
            if (g_gameMode == 7 && !(g_9bdb10 & (1 << i)))
                continue;
            if (g_gameMode == 8) {
                if (!(g_9bdb10 & (1 << i)))
                    continue;
                if (g_9e95c0 == 9 && g_9e9730 != i)
                    continue;
            }
            if (g_gameMode == 13 && !(g_9bdb10 & (1 << i)))
                continue;
            if (g_gameMode == 14 && !(g_9bdb10 & (1 << i)))
                continue;
            switch ((unsigned short)g_sceneId - 768) {
            case 2:
                if (r != 5)
                    continue;
                bit = 1 << i;
                if (g_9bdb10 & bit)
                    continue;
                FUN_00155780(i);
                FUN_001a0870(i);
                VG = 0;
                VG |= bit;
                SET(FUN_00193980);
                GOH(FUN_001395b0);
                break;
            case 3:
                if (r != 5)
                    continue;
                bit = 1 << i;
                if (!(g_9bdb10 & bit)) {
                    gfx_setFadeColors(0xff0000, 0xff0000, 0xff0000);
                    FUN_00155780(i);
                    FUN_001a0870(i);
                    VG = 0;
                    VG |= bit;
                    SET(FUN_00193980);
                    GOH(FUN_00310dd0);
                } else {
                    if (g_9bd9d0 == 255)
                        continue;
                    if (!(g_1d4d918 & 4))
                        continue;
                    if (g_1d4d918 & 0x20180)
                        continue;
                    FUN_003054d0();
                }
                break;
            case 7:
                if (r != 5)
                    continue;
                switch (g_9bda08) {
                case 10:
                    bit = 1 << i;
                    if (g_9bdb10 & bit)
                        continue;
                    FUN_00155780(i);
                    FUN_001a0870(i);
                    VG = 0;
                    g_9bda08 = 8;
                    VG |= bit;
                    SET(FUN_00193980);
                    GO(FUN_00329560);
                    break;
                case 11:
                    bit = 1 << i;
                    if (g_9bdb10 & bit)
                        continue;
                    FUN_00155780(i);
                    FUN_001a0870(i);
                    VG = 0;
                    g_9bda08 = 6;
                    VG |= bit;
                    SET(FUN_00193980);
                    GO(FUN_00329310);
                    break;
                case 12:
                    bit = 1 << i;
                    if (g_9bdb10 & bit)
                        continue;
                    FUN_00155780(i);
                    FUN_001a0870(i);
                    VG = 0;
                    g_9bda08 = 7;
                    VG |= bit;
                    SET(FUN_00193980);
                    GO(FUN_0017b3d0);
                    break;
                default:
                    continue;
                }
                break;
            case 8:
                if (r != 5)
                    continue;
                bit = 1 << i;
                if (g_9bdb10 & bit)
                    continue;
                FUN_00155780(i);
                FUN_001a0870(i);
                g_9bda48 = 0;
                VG = 0;
                VG |= bit;
                SET(FUN_00193980);
                GO(FUN_0015dbf0);
                break;
            case 0:
            case 9:
                if (r != 5)
                    continue;
                bit = 1 << i;
                if (g_9bdb10 & bit)
                    continue;
                FUN_00155780(i);
                FUN_001a0870(i);
                side_flushPending();
                break;
            case 1:
                if (r != 5)
                    continue;
                bit = 1 << i;
                if (g_9bdb10 & bit)
                    continue;
                FUN_00155780(i);
                FUN_001a0870(i);
                side_flushPending();
                FUN_00130800();
                break;
            case 4:
                if (r != 5)
                    continue;
                bit = 1 << i;
                if (g_9bdb10 & bit)
                    continue;
                FUN_00155780(i);
                FUN_001a0870(i);
                FUN_001a08b0(i);
                SET(scene_CntDemoB);
                GO(FUN_00170ae0);
                break;
            default:
                continue;
            }
        } else if (a2 == 0x200) {
            if (g_sceneId != 0x202) {
                if (g_sceneId == 0x201) {
                    g_9bdae0 |= 2;
                    SET(scene_MainMenu_C);
                    if (g_9bd9d0 != 255)
                        FUN_00156380((int)FUN_0017b830);
                }
            }
        } else if (a2 == 0x100) {
            switch (g_sceneId - 256) {
            case 0:
                if (last != 1) {
                    if (r & 1) {
                        SET(scene_TitleMenu);
                        last = 1;
                        GO(FUN_0017bca0);
                    } else {
                        SET(scene_Id200);
                        SET(scene_MainMenu_C);
                        last = 2;
                        GO(FUN_0017bca0);
                    }
                }
                break;
            case 4:
                if (last != 1) {
                    if (r & 1) {
                        SET(scene_TitleMenu);
                        last = 1;
                        GOH(FUN_001395b0);
                    } else {
                        SET(scene_Id200);
                        last = 2;
                        GOH(FUN_001395b0);
                    }
                }
                break;
            case 2:
                if (last != 1) {
                    if (r & 1) {
                        SET(scene_TitleMenu);
                        last = 1;
                        GOH(FUN_00310dd0);
                    } else {
                        SET(scene_Id200);
                        last = 2;
                        GOH(FUN_00310dd0);
                    }
                }
                break;
            case 3:
                if (last != 1) {
                    SIDE_PICK();
                    GO(FUN_00130130);
                }
                break;
            case 6:
                if (last != 1) {
                    SIDE_PICK();
                }
                break;
            default:
                continue;
            }
        } else if (a2 == 0) {
            switch (g_sceneId) {
            case 2:
                if (last != 1) {
                    SIDE_PICK();
                    GO(FUN_00163c10);
                }
                break;
            case 4:
                if (last != 1) {
                    SIDE_PICK();
                    GO(FUN_0017baa0);
                }
                break;
            case 8:
                if (last != 1) {
                    SIDE_PICK();
                    GO(FUN_003297d0);
                }
                break;
            default:
                continue;
            }
        }
    }
    FUN_001a0900();
    FUN_001a0790();
}
