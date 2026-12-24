#include "symbols.h"

extern void FUN_00127120(void *dst, void *src, int size);
extern char D_01D11E00[];

/* FUN_0030c520 0x30C520, 144 bytes: rotate a 0x10000-byte block by row * 0x100 bytes, the opposite way to FUN_0030c490 */
void FUN_0030c520(char *p, int row)
{
    FUN_00127120(D_01D11E00, p, 0x10000);
    FUN_00127120(p, D_01D11E00 + ((0x100 - row) << 8), row << 8);
    FUN_00127120(p + (row << 8), D_01D11E00, (0x100 - row) << 8);
}
