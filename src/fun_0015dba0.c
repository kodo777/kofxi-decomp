#include "symbols.h"

extern unsigned char g_9b4138;
extern void FUN_001a0cc0(void);
extern void FUN_0015dbf0(int);

/* FUN_0015dba0 0x15DBA0, 80 bytes */
void FUN_0015dba0(int p)
{
    if (g_9b4138 != 0) {
        FUN_001a0cc0();
        scene_change(FUN_0015dbf0, p);
    }
}
