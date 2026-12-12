#include "symbols.h"

extern unsigned char g_115f080[];
extern unsigned char g_9cb288;
extern unsigned char D_9BF240[];
extern unsigned char g_9cb250[];

#pragma opt_propagation off
/* FUN_002fd160 0x2FD160, 256 bytes */
int FUN_002fd160(void)
{
    unsigned char *p = g_115f080;

    if (save_bytesDiffer(p, &g_9cb288, 1))
        return 1;
    if (save_bytesDiffer(D_9BF240, p + 1, 0xC000))
        return 1;
    if (save_bytesDiffer((unsigned char *)&g_9cb280, p + 0xC001, 7))
        return 1;
    if (save_bytesDiffer((unsigned char *)&g_gameOpts, p + 0xC008, 11))
        return 1;
    if (save_bytesDiffer(&g_9cb268, p + 0xC013, 4))
        return 1;
    return save_bytesDiffer(g_9cb250, p + 0xC017, 18) != 0;
}
