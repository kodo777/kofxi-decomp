#include "symbols.h"

extern char g_3638a0[][4];
int FUN_00129e28(char *a, int b);

/* FUN_0017d260 0x17D260, 128 bytes */
int FUN_0017d260(int arg)
{
    int ret = 2;
    unsigned char i = 0;
    do {
        if (FUN_00129e28(g_3638a0[i], arg) == 0) {
            ret = 0;
            break;
        }
        i++;
    } while (i < 20);
    return ret;
}
