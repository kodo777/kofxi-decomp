#include "symbols.h"

extern char s_360d70[];
extern char g_9b4108[], g_9b4110[], g_9b4114[], g_9b4118[], g_9b411c[], g_9b4120[];
void FUN_0019f300(char *s);
void FUN_00322a70(void);
void FUN_0019acb0(void);
void FUN_0019adb0(void);
void FUN_0018f420(void *);

/* FUN_0015e550 0x15E550, 128 bytes */
void FUN_0015e550(void)
{
    FUN_0019f300(s_360d70);
    FUN_00322a70();
    FUN_0019acb0();
    FUN_0019adb0();
    FUN_0018f420(g_9b4108);
    FUN_0018f420(g_9b4110);
    FUN_0018f420(g_9b4114);
    FUN_0018f420(g_9b4118);
    FUN_0018f420(g_9b411c);
    FUN_0018f420(g_9b4120);
}
