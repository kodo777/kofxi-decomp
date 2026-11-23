/* NON-MATCHING best attempt: best 98.3%: full reconstruction written (outer switch on g_sceneId hoisted to a local id, 12 jump tables owned via --rodata 0x3defb0 0x3df304; inner g_9bda08 switches need every case 0..16 listed or CW drops the table, 84% -> 98.3%). Remaining: (1) prologue loop: target counts in a1 and copies to s0 (move s0,a1 in bnez delay), ours keeps i in s0; try a separate counter var. (2) case 0x30a: target 'addiu -1; sltiu 5' on g_9bda08; both '>=1&&<=5' (blez/slti) and a case 1..5 switch (beq chain) are wrong; try (unsigned)(g_9bda08 - 1) < 5. (3) case 0x30f: target passes x to FUN_0019eae0 without andi and s via move: use unsigned short x/s there like FUN_0019d430 (separate from the uchar x of case 0x308). (4) case 0x308 x lands in a0 not a2 (local order/reuse). Callee names: 0x328e10 scene_GameOver, 0x328c70/0x3291d0/0x329420 scene_Id307_E/F/G */
#include "symbols.h"

extern unsigned char FUN_0018a1c0(void);
extern unsigned char FUN_0018a490(void);
extern unsigned char sides_getB06Mask(void);
extern unsigned short FUN_00174c40(void);
extern int FUN_0019ef10(unsigned char a);
extern void FUN_001a0910(void);
extern void FUN_001a0a20(void);
extern void FUN_001a0ad0(void);
extern void FUN_0019eae0(unsigned short a);
extern void FUN_0019eb30(unsigned short a);
extern void FUN_0019eaf0(void);
extern void FUN_0019ec00(void);
extern void FUN_0019ecc0(void);
extern void FUN_00342770(void);
extern void FUN_00357f90(void);
extern void FUN_002ff690(void);
extern void FUN_00350740(int p);
extern void FUN_0034d4d0(int p);
extern void FUN_00358030(int p);
extern void scene_GameOver(int p);
extern void scene_Id307_E(int p);
extern void scene_Id307_G(int p);
extern void scene_Id307_F(int p);
extern void FUN_00342680(int p);
extern void FUN_00193980(int p);
extern void scene_AttractRanking(int p);
extern void scene_ReturnToTitle(int p);
extern void scene_GameOverExit(int p);
extern void scene_Id200(int p);
extern void scene_TitleMenu(int p);
extern void scene_LeaderSelect(int p);
extern void scene_Continue(int p);
extern void scene_Id307_B(int p);
extern void scene_Id307_C(int p);
extern void scene_Id307_D(int p);
extern void scene_NameEntry(int p);
extern signed char g_9bda08;
extern signed char g_9bd9f8;
extern unsigned short g_9bda88;

/* FUN_0019d740 0x19D740, 5024 bytes: scene exit dispatcher on g_sceneId */
void FUN_0019d740(int p)
{
    int m;
    unsigned char i;
    unsigned char x;
    unsigned char s;
    unsigned char bits;
    unsigned char j;
    unsigned char b;
    unsigned short id;

    FUN_001a0cf0();
    m = FUN_0018a1c0() & 3;
    for (i = 0; i < 4; i++) {
        if (!(m & (1 << i))) {
            break;
        }
    }
    id = g_sceneId;
    if (g_gameMode == 13 || g_gameMode == 14) {
        switch (id) {
        case 0x308:
            scene_change(FUN_0034d4d0, p);
            return;
        case 0x30a:
            scene_change(FUN_00350740, p);
            return;
        }
    }
    switch (id) {
    case 1:
        switch (FUN_00174c40()) {
        case 0:
            scene_change(scene_TitleMenu, p);
            return;
        case 1:
            scene_change(scene_Id200, p);
            return;
        case 2:
            scene_change(scene_AttractRanking, p);
            return;
        default:
            scene_change(scene_AttractRanking, p);
            return;
        }
    case 5:
        switch (FUN_00174c40()) {
        case 0:
            if (g_9e9718) {
                scene_change(FUN_00358030, p);
                return;
            }
            FUN_00156350((int)FUN_002ff690, scene_TitleMenu);
            return;
        case 1:
            scene_change(scene_Id200, p);
            return;
        case 2:
            scene_change(scene_AttractRanking, p);
            return;
        default:
            scene_change(scene_AttractRanking, p);
            return;
        }
    case 7:
        switch (FUN_00174c40()) {
        case 0:
            scene_change(scene_TitleMenu, p);
            return;
        case 1:
            scene_change(scene_Id200, p);
            return;
        case 2:
            scene_change(scene_ReturnToTitle, p);
            return;
        default:
            scene_change(scene_ReturnToTitle, p);
            return;
        }
    case 0x304:
        scene_change(scene_GameOver, p);
        FUN_001a0910();
        FUN_001a0ad0();
        break;
    case 0x305:
        scene_change(scene_CharaSelect, p);
        break;
    case 0x306:
        scene_change(scene_GameOverExit, p);
        break;
    case 0x307:
        switch (g_9bda08) {
        case 0:
            g_9bda08 = 0;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            scene_change(scene_LeaderSelect, p);
            return;
        case 9:
            scene_change(scene_LeaderSelect, p);
            return;
        case 10:
            g_9bda08 = 8;
            scene_change(scene_LeaderSelect, p);
            return;
        case 11:
            g_9bda08 = 6;
            scene_change(scene_LeaderSelect, p);
            return;
        case 12:
            g_9bda08 = 7;
            scene_change(scene_LeaderSelect, p);
            return;
        case 13:
            g_9bda08 = 14;
            scene_change(scene_Id307_C, p);
            return;
        case 14:
            if (g_gameMode == 10) {
                scene_change(FUN_00342680, p);
                slots_resetGlobals();
                FUN_001a0910();
                return;
            }
            g_9bda08 = 15;
            scene_change(scene_Id307_D, p);
            return;
        case 15:
            if (g_gameMode == 10) {
                scene_change(FUN_00342680, p);
                slots_resetGlobals();
                FUN_001a0910();
                return;
            }
            if (g_gameMode == 0 || g_gameMode == 4) {
                FUN_00342770();
            }
            g_9bda08 = 16;
            scene_change(scene_Id307_E, p);
            return;
        case 16:
            FUN_0019ec00();
            FUN_0019ecc0();
            if (g_9bda88 & 3) {
                scene_change(scene_NameEntry, p);
                FUN_001a0910();
                return;
            }
            scene_change(scene_GameOver, p);
            FUN_001a0910();
            FUN_001a0ad0();
            return;
        }
    case 0x308:
        if (m == 0) {
            if (g_gameMode == 1 || g_gameMode == 3 || g_gameMode == 5) {
                FUN_0019eaf0();
                scene_change(scene_CharaSelect, p);
                return;
            }
            b = sides_getB06Mask();
            x = 1;
            if (b & 1) {
                x = 0;
            }
            if (g_9bda18 == -1 || g_sides[x].h14 < g_9bda18) {
                if (g_9bd9f8 == 3) {
                    switch (FUN_0019ef10(x)) {
                    case 0:
                        scene_change(scene_LeaderSelect, p);
                        return;
                    case 1:
                        g_9bda08 = 1;
                        break;
                    case 2:
                        g_9bda08 = 2;
                        break;
                    case 3:
                        g_9bda08 = 3;
                        break;
                    case 4:
                        g_9bda08 = 4;
                        break;
                    case 5:
                        g_9bda08 = 5;
                        break;
                    default:
                        scene_change(scene_LeaderSelect, p);
                        return;
                    }
                    scene_change(FUN_00193980, p);
                    return;
                } else if (g_9bd9f8 == 4) {
                    switch (g_9bda08) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        g_9bda08 = 10;
                        scene_change(scene_Id307_G, p);
                        return;
                    case 6: case 7: case 8: case 9: case 10: case 11:
                    case 12: case 13: case 14: case 15: case 16:
                    default:
                        g_9bda08 = 8;
                        scene_change(scene_LeaderSelect, p);
                        return;
                    }
                } else if (g_9bd9f8 == 6) {
                    switch (g_9bda08) {
                    case 0:
                    case 8:
                        g_9bda08 = 11;
                        scene_change(scene_Id307_F, p);
                        return;
                    case 1: case 2: case 3: case 4: case 5: case 6: case 7:
                    case 9: case 10: case 11: case 12: case 13: case 14:
                    case 15: case 16:
                    default:
                        g_9bda08 = 6;
                        scene_change(scene_LeaderSelect, p);
                        return;
                    }
                } else if (g_9bd9f8 == 7) {
                    switch (g_9bda08) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        g_9bda08 = 7;
                        scene_change(scene_LeaderSelect, p);
                        return;
                    case 6:
                        g_9bda08 = 12;
                        scene_change(scene_Id307_B, p);
                        return;
                    case 7: case 8: case 9: case 10: case 11:
                    case 12: case 13: case 14: case 15: case 16:
                    default:
                        g_9bda08 = 7;
                        scene_change(scene_LeaderSelect, p);
                        return;
                    }
                } else {
                    scene_change(scene_LeaderSelect, p);
                    return;
                }
            }
            FUN_0019ec00();
            FUN_0019ecc0();
            if (g_9bda88 & 3) {
                scene_change(scene_NameEntry, p);
                FUN_001a0910();
                return;
            }
            scene_change(scene_GameOver, p);
            FUN_001a0910();
            FUN_001a0ad0();
            return;
        }
        switch (FUN_0018a490()) {
        case 0:
            if (g_9bd9f8 == 3) {
                switch (FUN_0019ef10(i)) {
                case 0:
                    scene_change(scene_LeaderSelect, p);
                    return;
                case 1:
                    g_9bda08 = 1;
                    break;
                case 2:
                    g_9bda08 = 2;
                    break;
                case 3:
                    g_9bda08 = 3;
                    break;
                case 4:
                    g_9bda08 = 4;
                    break;
                case 5:
                    g_9bda08 = 5;
                    break;
                default:
                    scene_change(scene_LeaderSelect, p);
                    return;
                }
                scene_change(FUN_00193980, p);
                return;
            } else if (g_9bd9f8 == 4) {
                switch (g_9bda08) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_9bda08 = 10;
                    scene_change(scene_Id307_G, p);
                    return;
                case 6: case 7: case 8: case 9: case 10: case 11:
                case 12: case 13: case 14: case 15: case 16:
                default:
                    g_9bda08 = 8;
                    scene_change(scene_LeaderSelect, p);
                    return;
                }
            } else if (g_9bd9f8 == 6) {
                switch (g_9bda08) {
                case 0:
                case 8:
                    g_9bda08 = 11;
                    scene_change(scene_Id307_F, p);
                    return;
                case 1: case 2: case 3: case 4: case 5: case 6: case 7:
                case 9: case 10: case 11: case 12: case 13: case 14:
                case 15: case 16:
                default:
                    g_9bda08 = 6;
                    scene_change(scene_LeaderSelect, p);
                    return;
                }
            } else if (g_9bd9f8 == 7) {
                switch (g_9bda08) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_9bda08 = 7;
                    scene_change(scene_LeaderSelect, p);
                    return;
                case 6:
                    g_9bda08 = 12;
                    scene_change(scene_Id307_B, p);
                    return;
                case 7: case 8: case 9: case 10: case 11:
                case 12: case 13: case 14: case 15: case 16:
                default:
                    g_9bda08 = 7;
                    scene_change(scene_LeaderSelect, p);
                    return;
                }
            } else {
                scene_change(scene_LeaderSelect, p);
                return;
            }
        case 1:
        case 2:
            FUN_0019ec00();
            FUN_0019ecc0();
            if (g_9bda88 & 3) {
                if (g_gameMode == 6) {
                    g_9bec44++;
                    FUN_00357f90();
                }
                scene_change(scene_NameEntry, p);
                FUN_001a0910();
                return;
            }
            if (g_settings.flags & 4) {
                scene_change(scene_Continue, p);
                FUN_001a0910();
                FUN_001a0a20();
                return;
            }
            scene_change(scene_GameOver, p);
            FUN_001a0910();
            FUN_001a0ad0();
            return;
        }
    case 0x309:
        scene_change(scene_CharaSelect, p);
        break;
    case 0x30a:
        bits = 0;
        for (j = 0; j < 4; j++) {
            if (!(g_9bdb10 & (1 << j))) {
                bits |= (unsigned char)(1 << j);
            }
        }
        if (bits & 3) {
            switch (g_9bda08) {
            case 1: case 2: case 3: case 4: case 5:
                scene_change(scene_LeaderSelect, p);
                return;
            }
        }
        scene_change(scene_CharaSelect, p);
        break;
    case 0x30b:
        scene_change(scene_LeaderSelect, p);
        break;
    case 0x30c:
        g_9bda88 = 0;
        if ((g_settings.flags & 4) && g_9bda08 < 12) {
            if ((g_9bdb00 & 3) == 3) {
                scene_change(scene_GameOver, p);
                FUN_001a0910();
                FUN_001a0ad0();
                return;
            }
            if (g_9bda18 != -1) {
                if (!(g_sides[0].h14 < g_9bda18)) {
                    scene_change(scene_GameOver, p);
                    FUN_001a0910();
                    FUN_001a0ad0();
                    return;
                }
                if (!(g_sides[1].h14 < g_9bda18)) {
                    scene_change(scene_GameOver, p);
                    FUN_001a0910();
                    FUN_001a0ad0();
                    return;
                }
            }
            scene_change(scene_Continue, p);
            FUN_001a0910();
            FUN_001a0a20();
            return;
        }
        scene_change(scene_GameOver, p);
        FUN_001a0910();
        FUN_001a0ad0();
        break;
    case 0x30d:
        scene_change(scene_LeaderSelect, p);
        break;
    case 0x30e:
        scene_change(scene_CharaSelect, p);
        break;
    case 0x30f:
        if (m == 0) {
            if (g_prevSceneId != 0x308) {
                scene_change(scene_GameOver, p);
                FUN_001a0910();
                FUN_001a0ad0();
                return;
            }
            b = sides_getB06Mask();
            x = 1;
            s = 0;
            if (b & 1) {
                s = x;
                x = 0;
            }
            if (g_9bda18 == -1 || g_sides[x].h14 < g_9bda18) {
                FUN_0019eae0(x);
                FUN_0019eb30(s);
                scene_change(scene_LeaderSelect, p);
                return;
            }
            FUN_0019ec00();
            FUN_0019ecc0();
            if (g_9bda88 & 3) {
                scene_change(scene_NameEntry, p);
                FUN_001a0910();
                return;
            }
            scene_change(scene_GameOver, p);
            FUN_001a0910();
            FUN_001a0ad0();
            return;
        }
        switch (FUN_0018a490()) {
        case 0:
            if (g_9bd9f8 == 4) {
                switch (g_9bda08) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_9bda08 = 10;
                    scene_change(scene_Id307_G, p);
                    return;
                case 6: case 7: case 8: case 9: case 10: case 11:
                case 12: case 13: case 14: case 15: case 16:
                default:
                    g_9bda08 = 8;
                    scene_change(scene_LeaderSelect, p);
                    return;
                }
            } else if (g_9bd9f8 == 6) {
                switch (g_9bda08) {
                case 0:
                case 8:
                    g_9bda08 = 11;
                    scene_change(scene_Id307_F, p);
                    return;
                case 1: case 2: case 3: case 4: case 5: case 6: case 7:
                case 9: case 10: case 11: case 12: case 13: case 14:
                case 15: case 16:
                default:
                    g_9bda08 = 6;
                    scene_change(scene_LeaderSelect, p);
                    return;
                }
            } else if (g_9bd9f8 == 7) {
                switch (g_9bda08) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_9bda08 = 7;
                    scene_change(scene_LeaderSelect, p);
                    return;
                case 6:
                    g_9bda08 = 12;
                    scene_change(scene_Id307_B, p);
                    return;
                case 7: case 8: case 9: case 10: case 11:
                case 12: case 13: case 14: case 15: case 16:
                default:
                    g_9bda08 = 7;
                    scene_change(scene_LeaderSelect, p);
                    return;
                }
            } else {
                scene_change(scene_LeaderSelect, p);
                return;
            }
        case 1:
        case 2:
            FUN_0019ec00();
            FUN_0019ecc0();
            if (g_9bda88 & 3) {
                scene_change(scene_NameEntry, p);
                FUN_001a0910();
                return;
            }
            if (g_settings.flags & 4) {
                scene_change(scene_Continue, p);
                FUN_001a0910();
                FUN_001a0a20();
                return;
            }
            scene_change(scene_GameOver, p);
            FUN_001a0910();
            FUN_001a0ad0();
            return;
        }
    default:
        scene_change(scene_GameOver, p);
        FUN_001a0910();
        FUN_001a0ad0();
        break;
    }
}
