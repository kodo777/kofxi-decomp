#include "symbols.h"

extern char s_4035b0[];
extern int g_1d11db8;

/* FUN_00307350 0x307350, 64 bytes */
void FUN_00307350(int a)
{
    char buf[256];
    FUN_001297c8(buf, s_4035b0, a);
    file_loadDataSync(buf, g_1d11db8);
}
