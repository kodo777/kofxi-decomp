#include "symbols.h"

/* fun_0017a530 0x17A530, 96 bytes */
/* desc: Chooses the clear-demo variant byte, using a separate picker for character 12. */
void result_selectClearVariant(unsigned char *p)
{
    p[0xBD] = result_getSideClearVariant();
    if (p[0xBC] == 12) {
        p[0xBD] = result_getTeamClearVariant();
    } else {
        p[0xBD] = result_getSideClearVariant();
    }
}
