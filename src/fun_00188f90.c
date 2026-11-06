#include "symbols.h"
#include "actor.h"

/* FUN_00188f90 0x188F90, 112 bytes */
int FUN_00188f90(char *p)
{
    if (((Actor *)p)->state & 0x840) return -1;
    if (((Actor *)p)->flags490 & 3) return -1;
    if (((Actor *)p)->flags494 & 0x08000400) return -1;
    return -(char)(((((Actor *)p)->b4a4 & 0x80) != 0) ^ 1);
}
