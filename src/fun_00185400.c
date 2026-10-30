#include "symbols.h"

/* FUN_00185400 0x185400, 32 bytes */
int FUN_00185400(char *arg0)
{
    if (!(*(int *)(arg0 + 0x498) & 0x800000)) {
        return 0x10;
    }
    return 0;
}
