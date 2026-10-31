/* NON-MATCHING best attempt: best 79.4%: table-index tail matches via (g_363c60+idx*3)[a2]; branch layout differs (target tests a1==1 first, case0 inline, default b to sll; if/else and switch variants all reorder) */
#include "symbols.h"

/* FUN_0017fba0 0x17FBA0, 128 bytes */
unsigned char FUN_0017fba0(char *a0, int a1, int a2)
{
    int idx;
    char *o;

    if (a1 == 1) {
        if (*(int *)(a0 + 0xdc) & 0x100000) return 3;
        idx = (unsigned char)a0[0x27f] & 0xf;
    } else if (a1 == 0) {
        o = *(char **)(a0 + 0x518);
        if (*(int *)(o + 0xdc) & 0x100000) return 3;
        idx = (unsigned char)o[0x27f] & 0xf;
    } else {
        idx = (int)a0;
    }
    return (g_363c60 + idx * 3)[a2];
}
