#include "symbols.h"

extern int FUN_00171ab0(int a);
extern int FUN_001682e0(int a, int b, int c, int d);
extern int FUN_00173650(int a, int b, int c, int d);

/* FUN_00166d60 0x166D60, 192 bytes */
int FUN_00166d60(char *a, char *b)
{
    int r = FUN_00171ab0(*(int *)(a + 0xdc));
    int c = *(unsigned char *)(b + 0x24);
    int ret = 1;
    if (c != 0) {
        if (*(unsigned short *)(b + 0xe) & 2) {
            ret = FUN_001682e0(r, *(unsigned short *)(b + 8), c & 0xff, 1);
        } else {
            ret = FUN_001682e0(r, *(unsigned short *)(b + 8), c & 0xff, 0);
        }
        return ret;
    } else {
        unsigned short d = *(unsigned short *)(b + 0x12);
        if (d != 0) {
            if (*(unsigned short *)(b + 0xe) & 2) {
                return FUN_00173650(r, *(unsigned short *)(b + 8), d, 1);
            } else {
                return FUN_00173650(r, *(unsigned short *)(b + 8), d, 0);
            }
        }
    }
    return 1;
}
