#include "symbols.h"

extern int g_9b4850, g_9b4858, g_9b4860;
extern unsigned char g_9bdad0;
extern char g_9b4868;
void FUN_00322b60(void);
void FUN_003236d0(void);
int FUN_00323b40(int a, int b);
void FUN_0014e340(void);
void FUN_001a0c70(int a);
unsigned short FUN_00171b30(int a, int b);

/* FUN_00170ec0 0x170EC0, 672 bytes */
void FUN_00170ec0(void)
{
    unsigned char i;
    int s;
    unsigned short pad;

    for (i = 0; i < g_9bdaa0; i++) {
        if (g_9bdb00 & (1 << (unsigned char)i)) {
            s = (unsigned char)i;
        }
    }
    switch (g_9b4850) {
    case 0:
        side_setReady();
        FUN_001a0c70((unsigned char)s);
        gfx_setFadeColors(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        FUN_00322b60();
        FUN_00323890(0, 1, 0);
        g_9b4850 = 1;
        break;
    case 1:
        if (FUN_00323b40(0, 0) != 0) {
            FUN_003236d0();
            g_9b4850 = 0x10;
    case 0x10:
            pad = FUN_00171b30(s, 2);
            if (g_9bdad0 & (1 << s)) {
                g_9b4858 = 0;
                g_9b4860 = 20;
            }
            if ((pad & 0x1F00) && g_9b4860 < 18) {
                g_9b4858 = 0;
                g_9b4860 = g_9b4860 - 1;
            }
            if (g_9b4858 >= 60) {
                g_9b4858 = 0;
                g_9b4860 = g_9b4860 - 1;
            }
            if (g_9b4860 < 0) {
                FUN_003236d0();
                g_9b4850 = 0x20;
                g_9b4860 = 0;
                goto l20;
            }
            if (g_9b4858 == 0) {
                FUN_003236d0();
                FUN_00322b60();
                FUN_00323890(1, 1, 0);
            }
            g_9b4858 = g_9b4858 + 1;
        }
        break;
    case 0x20:
    l20:
        FUN_0014e340();
        FUN_00322b60();
        FUN_00323890(2, 1, 0);
        g_9b4850 = 0x21;
        break;
    case 0x21:
        if (FUN_00323b40(2, 0) != 0) {
            g_9b4850 = 0x30;
        }
        break;
    case 0x30:
        g_9b4868 = 1;
        break;
    }
}
