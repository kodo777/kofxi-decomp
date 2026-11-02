#include "symbols.h"

extern int FUN_0013e200(int);
extern int FUN_0013e280(int, int);

/* FUN_0013c530 0x13C530, 112 bytes */
int FUN_0013c530(char *p)
{
    int r;
    if (FUN_0013e200(3) == 0) {
        return 0;
    }
    r = FUN_0013e280(1, 3);
    switch (r) {
    case 0:
        *(short *)(p + 576) = 0;
        break;
    case 1:
        *(short *)(p + 576) = 1;
        break;
    case 2:
        *(short *)(p + 576) = 2;
        break;
    }
    return 1;
}
