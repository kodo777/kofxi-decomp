#include "symbols.h"

void FUN_00357ec0(unsigned short a);

/* FUN_00357f90 0x357F90, 160 bytes */
void FUN_00357f90(void)
{
    if (g_9bec44 >= 5) FUN_00357ec0(4);
    if (g_9bec44 >= 10) FUN_00357ec0(1);
    if (g_9bec44 >= 15) FUN_00357ec0(2);
    if (g_9bec44 >= 20) FUN_00357ec0(8);
    if (g_9bec44 >= 25) FUN_00357ec0(16);
}
