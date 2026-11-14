/* NON-MATCHING best attempt: best 99.7%: only 'daddiu a0,zero,1' vs our 'addiu' (x=1 hoisted const copied to s0 via s=x, then x=0, passed to FUN_0019eae0). x as unsigned char/uchar proto gave extra andi/v1 (98.1-98.4%); case 4 needs split returns (if mode==14 {change; return;} change; return;) to avoid threaded b end; m local uchar needed for andi 0xff */
#include "symbols.h"
#include "challenge.h"

extern void FUN_00155dc0(int a);
extern void FUN_001a0910(void);
extern void FUN_001a0a20(void);
extern void FUN_001a0ad0(void);
extern void FUN_0019eae0(int a);
extern void FUN_0019eb30(int a);
extern void FUN_00350530();
extern void FUN_00351c90();
extern unsigned char FUN_0018a1c0(void);
extern unsigned char FUN_0018a490(void);
extern int FUN_0019d250(void);
extern void scene_GamePlay(int p);
extern void scene_WinQuote_A(int p);
extern void scene_WinQuote_B(int p);
extern void scene_LeaderSelect(int p);
extern void scene_Continue(int p);
extern void scene_GameOver(int p);
extern void scene_Id307_A(int p);
extern void scene_NameEntry(int p);
extern void scene_CharaSelect(int p);
extern signed char g_9bda08;

/* FUN_0019d430 0x19D430, 784 bytes */
void FUN_0019d430(int p)
{
    unsigned short r;
    int s;
    int x;
    unsigned char m;

    FUN_001a0cf0();
    FUN_0018a1c0();
    if (g_sceneId == 0x102) {
        FUN_00155dc0(p);
        FUN_001a0910();
        return;
    }
    r = FUN_0019d250();
    if (g_gameMode == 13 || g_gameMode == 14) {
        switch (r) {
        case 1:
        case 2:
            if (g_gameMode == 14) {
                if (FUN_0018a490() != 0) {
                    FUN_00350530();
                    return;
                }
            } else {
                scene_change(FUN_00351c90, p);
                return;
            }
            break;
        case 4:
            if (g_gameMode == 14) {
                scene_change(FUN_00350530, p);
                return;
            }
            scene_change(FUN_00351c90, p);
            return;
        }
    }
    switch (r) {
    case 0:
        scene_change(scene_GamePlay, p);
        break;
    case 1:
        if (g_gameMode == 7 && g_challenge.b00 == 8) {
            scene_change(scene_LeaderSelect, p);
        } else {
            scene_change(scene_WinQuote_A, p);
        }
        break;
    case 2:
        m = sides_getB06Mask();
        x = 1;
        s = 0;
        if (m & 1) {
            s = x;
            x = 0;
        }
        FUN_0019eae0(x);
        FUN_0019eb30(s);
        scene_change(scene_WinQuote_B, p);
        break;
    case 3:
        scene_change(scene_Continue, p);
        FUN_001a0910();
        FUN_001a0a20();
        break;
    case 4:
        scene_change(scene_GameOver, p);
        FUN_001a0910();
        FUN_001a0ad0();
        break;
    case 5:
        scene_change(scene_WinQuote_A, p);
        break;
    case 6:
        scene_change(scene_Id307_A, p);
        g_9bda08 = 13;
        break;
    case 7:
        scene_change(scene_NameEntry, p);
        FUN_001a0910();
        break;
    case 8:
        scene_change(scene_CharaSelect, p);
        break;
    case 9:
        scene_change(scene_LeaderSelect, p);
        break;
    default:
        scene_change(scene_WinQuote_A, p);
        break;
    }
}
