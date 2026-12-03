#include "symbols.h"

extern void FUN_0019f6f0(void *p);
extern void FUN_0019f700(void *p);

/* scene_getDispatchChoiceStub 0x174C40, 48 bytes */
/* desc: Fills two local buffers and always returns 0, which the next-scene dispatcher switches on to pick a scene. */
int scene_getDispatchChoiceStub(void)
{
    char b[32];
    char a[48];
    FUN_0019f6f0(b);
    FUN_0019f700(a);
    return 0;
}
