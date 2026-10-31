#include "symbols.h"

/* FUN_00188f90 0x188F90, 112 bytes */
int FUN_00188f90(char *p)
{
    if (*(unsigned int *)(p + 0x48C) & 0x840) return -1;
    if (*(unsigned int *)(p + 0x490) & 3) return -1;
    if (*(unsigned int *)(p + 0x494) & 0x08000400) return -1;
    return -(char)(((*(unsigned char *)(p + 0x4A4) & 0x80) != 0) ^ 1);
}
