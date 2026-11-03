#include "symbols.h"

extern char *FUN_0018a010(int p);
int FUN_0018a210(unsigned int a);

/* fun_0013d7e0 0x13D7E0, 128 bytes */
int FUN_0013d7e0(char *a)
{
    char *o;
    int v;

    o = FUN_0018a010(*(int *)(a + 220));
    if (o == 0) {
        return 1;
    }
    v = (short)FUN_0018a210(*(unsigned int *)(a + 220));
    if ((short)FUN_0018a210(*(unsigned int *)(o + 220)) < v) {
        return 1;
    }
    return 2;
}
