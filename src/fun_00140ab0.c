#include "symbols.h"

extern int FUN_00141510(int a, int b, int c);
extern void FUN_00140f50(int a, int b, int c);

/* fun_00140ab0 0x140AB0, 96 bytes */
void FUN_00140ab0(int a, int b)
{
    if (FUN_00141510(6, a, b) == 0) {
        FUN_00140f50(a, b, 1);
    }
}
