#include "symbols.h"
extern int FUN_0013e750(int a, int i);

extern int com_getScriptOpIndex(int a, int i);

/* FUN_0013f9b0 0x13F9B0, 176 bytes */
int FUN_0013f9b0(char *a)
{
    unsigned char *p = *(unsigned char **)(a + 520) + 1;

    if (!FUN_0013e750(p[0], 8)) {
        return 0;
    }
    switch ((unsigned char)com_getScriptOpIndex(p[0], 8)) {
    case 0: return 6;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    }
    return 0;
}
