#include "symbols.h"
void FUN_001ba088(int a, int b);
void FUN_001bb010(int a, int b);

extern int g_8fe4c0;
extern unsigned char g_415ce8;
extern unsigned char g_35e058;
extern unsigned char g_35e068;

/* slots_resetGlobals 0x14CC60, 80 bytes */
void slots_resetGlobals(void)
{
    FUN_001ba088(g_8fe4c0, -999);
    FUN_001bb010(g_8fe4c0, 1);
    g_415ce8 = 0;
    g_35e058 = 0xFF;
    g_35e068 = 0xFF;
}
