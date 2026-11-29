#include "symbols.h"

/* FUN_00144c30 0x144C30, 64 bytes */
int FUN_00144c30(int a, char *b)
{
    *(int *)(b + 0x3FC) = a;
    if (*(unsigned char *)(b + 0x438) & 4) {
        FUN_00141c70((Actor *)(b));
    } else {
        *(unsigned char *)(b + 0x438) &= 0xFD;
    }
    return 0x10;
}
