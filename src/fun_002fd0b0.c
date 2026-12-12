#include "symbols.h"

extern void FUN_00127120(void *dst, void *src, int n);
extern unsigned char g_115f080[];
extern unsigned char g_9cb288;
extern unsigned char D_9BF240[];
extern unsigned char g_9cb250[];

#pragma opt_propagation off
/* FUN_002fd0b0 0x2FD0B0, 176 bytes */
void FUN_002fd0b0(void)
{
    unsigned char *p = g_115f080;

    FUN_00127120(p, &g_9cb288, 1);
    FUN_00127120(p + 1, D_9BF240, 0xC000);
    FUN_00127120(p + 0xC001, (void *)&g_9cb280, 7);
    FUN_00127120(p + 0xC008, &g_gameOpts, 11);
    FUN_00127120(p + 0xC013, &g_9cb268, 4);
    FUN_00127120(p + 0xC017, g_9cb250, 18);
}
