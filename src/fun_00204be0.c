#include "symbols.h"
#include "menuctx.h"

extern unsigned char D_3998A0[];
extern char D_3998F0[];
extern char s_39a13c[];
extern char s_39a148[];
extern int FUN_0012a0f8(char *s);
extern void FUN_00204480(int a0, int a1, char *a2);
extern void FUN_002049c0(int a0, int a1, char *s, int a3);

/* FUN_00204be0 0x204BE0, 320 bytes */
void FUN_00204be0(int x, int y)
{
    int n;
    int px = x;
    char *s = D_3998F0 + D_3998A0[g_menuCtx->f0] * 19;
    n =FUN_0012a0f8(s);
    px -= (n / 2) * 18;
    if (n % 2) px -= 8;
    if ((unsigned)g_9bda70 % 60 * 255 / 60 > 136) {
        FUN_00204480(px - 20, y, s_39a13c);
        FUN_00204480(px + n * 16 + 4, y, s_39a148);
    }
    FUN_002049c0(px, y, s, 128);
}
