#include "symbols.h"

extern int obj_scriptRequest(char *obj, unsigned short v);

/* FUN_0032af40 0x32AF40, 64 bytes */
int FUN_0032af40(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (*(unsigned short *)(b + 0x23c) >= a[1]) {
        obj_scriptRequest(b, v);
    }
    return 2;
}
