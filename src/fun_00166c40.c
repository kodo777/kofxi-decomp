#include "symbols.h"

extern int FUN_00171ab0(int a);
extern int FUN_00171ff0(int a, int b, int c);
extern int FUN_001735d0(int a, unsigned short b, unsigned short c, unsigned short d);

/* FUN_00166c40 0x166C40, 288 bytes */
int FUN_00166c40(int obj, unsigned short *b)
{
    int v;
    int h = FUN_00171ab0(*(int *)(obj + 0xDC));
    unsigned char *p = (unsigned char *)b;

    if ((b[0xE] & 0x100) && p[0x28] != 0)
        return 0;
    switch (b[6]) {
    case 0:
        v = (unsigned short)((unsigned short)FUN_00171ff0(h, 2, p[0x28]) & 0x3F00);
        break;
    case 1:
        v = (unsigned short)((unsigned short)FUN_00171ff0(h, 3, p[0x28]) & 0x3F00);
        break;
    case 2:
        v = (unsigned short)((unsigned short)FUN_00171ff0(h, 1, p[0x28]) & 0x3F00);
        break;
    case 3:
        v = (unsigned short)(~(unsigned short)FUN_00171ff0(h, 1, p[0x28]) & 0x3F00);
        break;
    }
    return FUN_001735d0(v, b[4], b[3], b[7] & 2);
}
