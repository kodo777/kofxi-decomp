#include "symbols.h"

extern void bullet_updateHoming(int a, int b);

/* FUN_00148e60 0x148E60, 48 bytes */
int FUN_00148e60(int a, int b, int c)
{
    bullet_updateHoming(b, c);
    return 0;
}
