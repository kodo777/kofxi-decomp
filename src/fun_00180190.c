#include "symbols.h"

extern void FUN_0033ab40(void);

/* FUN_00180190 0x180190, 160 bytes */
int FUN_00180190(char *a, char *b)
{
    unsigned char k = (unsigned char)(*(unsigned char *)(b + 12) - 28);
    char *p = *(char **)(a + 0x518);

    switch (k) {
    case 0:
        if (*(unsigned char *)(p + 0x280) & 0x80) {
            b[12] = 2;
        } else {
            *(unsigned int *)(a + 0x530) |= 0x400;
        }
        break;
    case 1:
        if (*(unsigned char *)(p + 0x280) & 0x40) {
            b[12] = 2;
        } else {
            *(unsigned int *)(a + 0x530) |= 0x400;
        }
        break;
    case 2:
        *(unsigned int *)(a + 0x530) |= 0x800;
        break;
    }
    FUN_0033ab40();
    return -1;
}
