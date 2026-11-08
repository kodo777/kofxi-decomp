#include "symbols.h"

extern char s_4053b0[];
extern char g_1de4318[];
extern unsigned char g_1de4328;
extern unsigned char g_1de4329;
extern unsigned char g_1de4330;
extern unsigned char g_9bdaf8;
extern unsigned short g_1dfbe96;
extern int FUN_002ed2f0(int *p, int n, char *a, char *b);
extern void FUN_0010f948(char *s, int v);
extern void rand_fillFloatTable(void);
extern void FUN_00350360(int v);
extern void FUN_00346c60(int v);

/* FUN_00350c30 0x350c30, 224 bytes */
void FUN_00350c30(void)
{
    char a[8];

    if (FUN_002ed2f0(&g_1dfbec0, 4, a, &a[7]) != 0) {
        FUN_0010f948(s_4053b0, g_1dfbec0);
        FUN_001272d8(g_1de4318, 0xFF, 10);
        g_1de4330 = 0;
        g_1de4328 = 0;
        g_1de4329 = 0;
        g_gameMode = 0xD;
        rand_fillFloatTable();
        g_9bdb10 = 3;
        g_9bdaf8 = 2;
        FUN_00350360(g_9e9490);
    }
    g_1dfbe96 = g_1dfbe96 - 1;
    if (g_1dfbe96 == 0) {
        FUN_00346c60(9);
    }
}
