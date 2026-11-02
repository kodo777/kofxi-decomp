#include "symbols.h"

extern char s_3d16b8[];
extern void FUN_0019f300(char *s);
extern void FUN_00322a70(void);

/* FUN_00329fc0 0x329FC0, 48 bytes */
void FUN_00329fc0(void)
{
    task_initPool();
    FUN_0019f300(s_3d16b8);
    FUN_00322a70();
}
