#include "symbols.h"

extern void actor_runPostUpdate(char *p);

/* FUN_0016abe0 0x16ABE0, 16 bytes */
void FUN_0016abe0(char *p)
{
    actor_runPostUpdate(*(char **)(p + 16));
}
