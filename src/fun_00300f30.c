#include "symbols.h"

/* fun_00300f30 0x300F30, 96 bytes */
void FUN_00300f30(void)
{
    int i;
    int *p = &g_1dfbeb0;

    for (i = 0; i < 3; i++, p++) {
        if (*p != 0) {
            task_destroy(*p);
            *p = 0;
        }
    }
}
