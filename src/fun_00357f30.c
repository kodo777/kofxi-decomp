#include "symbols.h"

extern unsigned char g_3d9960[];
void FUN_00357ec0(unsigned short a);

/* FUN_00357f30 0x357F30, 96 bytes */
void FUN_00357f30(unsigned char a)
{
    unsigned int i;
    unsigned char *p = g_3d9960;

    for (i = 0; i < 12; i++) {
        if (a == p[0]) {
            FUN_00357ec0(p[1]);
        }
        p += 2;
    }
}
