#include "symbols.h"

extern char s_364290[];
extern int g_9bcee0;
extern int g_9bcee4;
extern int g_9bcee8;
extern int g_9bceec;
extern void debug_nameStub(char *s);

/* FUN_0018f880 0x18F880, 80 bytes */
void FUN_0018f880(void)
{
    g_9bcee0 = 0;
    g_9bcee4 = 0;
    g_9bcee8 = 0;
    g_9bceec = 0;
    debug_nameStub(s_364290);
    file_freeExtraBlocks();
}
