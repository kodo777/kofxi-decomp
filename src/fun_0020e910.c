#include "symbols.h"

extern void FUN_0020e820(char *a, char *b, int c);

/* FUN_0020e910 0x20E910, 128 bytes */
void FUN_0020e910(int sel, char *a1, char *p)
{
    int i = 0;
    if (*(unsigned short *)p != 0xffff) {
        do {
            FUN_0020e820(a1, p, i == sel);
            p += 20;
            i++;
        } while (*(unsigned short *)p != 0xffff);
    }
}
