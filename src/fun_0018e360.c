#include "symbols.h"

extern unsigned char *FUN_0018de30(int a, int b);

/* FUN_0018e360 0x18E360, 160 bytes */
unsigned char *FUN_0018e360(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char *p;
    switch (b) {
    case 0:
        p = FUN_0018de30(a, 3);
        if (p != 0) {
            return p + c * 6;
        }
        break;
    case 1:
        p = FUN_0018de30(a, 4);
        if (p != 0) {
            return p + c * 6;
        }
        break;
    }
    return 0;
}
