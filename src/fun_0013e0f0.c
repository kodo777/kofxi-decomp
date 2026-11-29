#include "symbols.h"
extern int FUN_0013e750(int a, int i);

extern int com_getScriptOpIndex(int a, int i);

/* FUN_0013e0f0 0x13E0F0, 128 bytes */
int FUN_0013e0f0(int a)
{
    if (FUN_0013e750(a, 2)) {
        int q = com_getScriptOpIndex(a, 2) / 5;
        if (q == 1 || q == 3) {
            return 1;
        }
        return 0;
    }
    return 2;
}
