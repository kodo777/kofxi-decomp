#include "symbols.h"

extern void FUN_00301ae0(int, int);
extern void FUN_00301600(int);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
extern void FUN_00302e50(char *, int, int, int, int, int);
extern void FUN_00302ae0(char *, int, int);
extern void FUN_003417f0(int);
extern void FUN_00341cc0(void);
extern int FUN_0032fd40(void);
extern char s_3d3c5c[];
extern char s_3d3c38[];
extern char s_3d3c44[];
extern char s_3d3c50[];
extern int g_3d3ee8[];

/* FUN_00340e10 0x340E10, 416 bytes */
void FUN_00340e10(void)
{
    if (g_1dde818 == 0) {
        g_1dde818++;
        FUN_00301ae0(0, 1);
        FUN_00301600(4);
        FUN_00302ea0(0, -16, -1, 640, 480, 0, 0, 16, 16, (unsigned char)g_1dde7e8, 0, 0);
    } else if (g_1dde818 == 1) {
        FUN_003417f0(g_1ddea68 + g_1ddea64 * g_3d3ee8[g_1ddea78]);
        g_1dde7e8 = 255;
        g_1dde818++;
        FUN_0032fd40();
    } else {
        FUN_00341cc0();
        if (g_1ddea74 != 0) {
            FUN_00302e50(s_3d3c5c, 0, 380, 640, 64, 160);
            FUN_00302ae0(s_3d3c38, 0, 380);
            FUN_00302ae0(s_3d3c44, 192, 380);
            FUN_00302ae0(s_3d3c50, 448, 380);
        }
        if (g_1dde818 == 2 && FUN_0032fd40()) {
            g_1dde818 = 3;
        }
    }
}
