#include "symbols.h"

/* FUN_00168240 0x168240, 64 bytes */
void FUN_00168240(char *obj, unsigned short val)
{
    int i = 0;
    char *p = obj;

    do {
        if (*(unsigned short *)(p + 0x3ba) == *(unsigned short *)(obj + 0xec)) {
            *(unsigned short *)(p + 0x3ba) = val;
        }
        i++;
        p += 28;
    } while (i < 2);
}
