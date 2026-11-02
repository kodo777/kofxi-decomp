#include "symbols.h"

extern char s_365bb0[];
extern int g_9bcf30;
extern void FUN_0019f300(char *s);
extern void FUN_00322a70(void);
extern void FUN_0018f5a0(void);
extern void FUN_0018f420(void *);

/* FUN_00193d10 0x193D10, 80 bytes */
void FUN_00193d10(void)
{
    task_initPool();
    FUN_0019f300(s_365bb0);
    FUN_00322a70();
    FUN_0018f5a0();
    FUN_0018f420(&g_9bcf30);
}
