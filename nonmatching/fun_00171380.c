/* NON-MATCHING best attempt: best 99.2%: needs unit --rodata 0x3635D0 0x363630 and pad declared before tbl; only a lui v1 (g_9b4860) scheduling swap in the g_9b4858<0 block remains (target: lui v1;li a1,60;lw a0;lui v1;addiu;sw). tried -- form, temp t2 (loses dsll32), g_9b4860=g_9b4860-1, +=-1, -=1, int *q=&g_9b4860, t=g_9b4860 before the 60 store, both postfix --, swapping 4860/4858 order (worse), local c=g_9b4858 with c=60 (loses an insn, worse); all non-worse variants give the identical 1-insn swap; candidate for permuter */
#include "symbols.h"

extern int g_9b4828;
extern int g_9b4858;
extern int g_9b4860;
extern unsigned char g_9b4830;
extern unsigned char g_9bd9d8;
extern void director_resetSlots(void);
extern int director_isCtrlDone(int a, int b);
extern void director_killAllTasks(void);
extern void FUN_0014e3f0(int, int);
extern void snd_startFade0(void);
extern int pad_getSlotInput(int a, int b);

/* FUN_00171380 0x171380, 1040 bytes */
void FUN_00171380(int **a)
{
    unsigned short pad = 0;
    int tbl[3][7] = {
        { 1, 0, 2, 3, 4, 5, 0 },
        { 7, 6, 8, 9, 10, 11, 0 },
        { 13, 12, 14, 15, 16, 17, 0 }
    };
    int idx;
    int t2;
    int *p = a[4];

    switch (g_settings.b07) {
    case 0: idx = 0; break;
    case 1: idx = 1; break;
    case 2: idx = 2; break;
    default: idx = 0; break;
    }

    switch (g_9b4828) {
    case 0:
        gfx_setFadeColors(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        director_resetSlots();
        *p = tbl[idx][0];
        director_createCtrlTask(*p, 1, 0);
        g_9b4858 = 60;
        g_9b4860 = 9;
        g_9b4828 = 1;
    case 1:
        if (director_isCtrlDone(*p, 0) == 0) {
            return;
        }
        director_killAllTasks();
        g_9b4828 = 16;
    case 16:
        director_resetSlots();
        *p = tbl[idx][1];
        director_createCtrlTask(*p, 1, 0);
        g_9b4828 = 17;
    case 17:
        if (g_9bdb10 & 1) {
            pad = pad_getSlotInput(0, 2);
        } else if (g_9bdb10 & 2) {
            pad = pad_getSlotInput(1, 2);
        } else if (g_9bdb10 & 4) {
            pad = pad_getSlotInput(2, 2);
        } else if (g_9bdb10 & 8) {
            pad = pad_getSlotInput(3, 2);
        }
        if (g_9b4858 < 0) {
            g_9b4858 = 60;
            g_9b4860 += -1;
        }
        g_9b4858 = g_9b4858 - 1;
        if (g_9b4860 < 0) {
            g_9b4860 = 0;
            pad |= 0x800;
        }
        if (pad & 0x700) {
            if (pad & 0x100) {
                g_9bd9d8 = 1;
                *p = tbl[idx][2];
            } else if (pad & 0x200) {
                g_9bd9d8 = 2;
                *p = tbl[idx][3];
            } else if (pad & 0x400) {
                g_9bd9d8 = 4;
                *p = tbl[idx][4];
            }
            g_9b4828 = 32;
        } else if (pad & 0x800) {
            g_9bd9d8 = 0;
            *p = tbl[idx][5];
            g_9b4828 = 32;
        }
        break;
    case 32:
        FUN_0014e3f0(294, 0);
        snd_startFade0();
        director_createCtrlTask(*p, 1, 0);
        g_9b4828 = 33;
        break;
    case 33:
        if (director_isCtrlDone(*p, 0) != 0) {
            gfx_setFadeColors(0, 0, 0);
            g_9b4828 = 48;
        }
        break;
    case 48:
        g_9b4830 = 1;
        break;
    }
}
