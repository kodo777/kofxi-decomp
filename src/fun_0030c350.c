#include "symbols.h"

extern void FUN_00127120(void *dst, void *src, int size);
extern char D_01D11E00[];

/* FUN_0030c350 0x30C350, 160 bytes */
void FUN_0030c350(char *p, int shift)
{
    int i;
    int rest = 0x100 - shift;

    FUN_00127120(D_01D11E00, p, 0x10000);
    for (i = 0; i < 0x100; i++) {
        FUN_00127120(p + i * 0x100 + shift, D_01D11E00 + i * 0x100, rest);
        FUN_00127120(p + i * 0x100, D_01D11E00 + i * 0x100 + rest, shift);
    }
}
