#include "symbols.h"
#include "menuctx.h"

extern unsigned char D_3998A0[];
extern char D_3998F0[];
extern int FUN_0012a0f8(char *s);
extern void FUN_002049c0(int a, int b, char *c, int d);

/* FUN_00204b10 0x204B10, 208 bytes */
void FUN_00204b10(int a, int b, int c)
{
    char *p = D_3998F0 + D_3998A0[*(int *)g_menuCtx] * 19;
    int n = FUN_0012a0f8(p);
    int x = a - (n / 2) * 18;
    if (n % 2 != 0) {
        x -= 8;
    }
    FUN_002049c0(x, b, p, c);
}
