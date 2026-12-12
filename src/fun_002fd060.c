#include "symbols.h"

extern int FUN_0011e200(void);
extern void FUN_001284a8(char *s);
extern char s_403060[];
extern unsigned char g_1cb0c40;
extern unsigned char g_1cb0c38;

/* FUN_002fd060 0x2FD060, 80 bytes */
void FUN_002fd060(void)
{
    if (FUN_0011e200() < 0) {
        FUN_001284a8(s_403060);
        *(int *)1 = 1;
    }
    g_1cb0c40 = 0;
    g_1cb0c38 = 0;
}
