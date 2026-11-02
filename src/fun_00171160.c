#include "symbols.h"

/* FUN_00171160 0x171160, 80 bytes */
extern char s_363420[];
extern int g_9b4870, g_9b4874;
extern void FUN_0019f300(char *s);
extern void FUN_00322a70(void);
extern void FUN_0018f420(void *);

void FUN_00171160(void)
{
    task_initPool();
    FUN_0019f300(s_363420);
    FUN_00322a70();
    FUN_0018f420(&g_9b4870);
    FUN_0018f420(&g_9b4874);
}
