#include "symbols.h"

extern int g_3dcb6c[];

/* com_isScriptOpInGroup 0x13E750, 160 bytes */
int com_isScriptOpInGroup(unsigned char a, int i)
{
    if (i == 0) {
        if (a <= g_comOpGroupLast[i]) {
            return 1;
        }
    } else {
        if (!(i < 20)) {
            return 0;
        }
        if (a > g_3dcb6c[i]) {
            if (a <= g_comOpGroupLast[i]) {
                return 1;
            }
        }
    }
    return 0;
}
