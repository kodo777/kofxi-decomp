#include "symbols.h"

extern int FUN_0018b570(char *p);
extern void FUN_0018b580(char *p);

/* FUN_0018b5a0 0x18B5A0, 80 bytes */
char FUN_0018b5a0(char *p)
{
    char r = FUN_0018b570(p);
    if (r) {
        FUN_0018b580(p);
    }
    return r;
}
