#include "symbols.h"

extern void FUN_001017f0();
extern void FUN_00101150();

/* FUN_00312930 0x312930, 224 bytes */
void FUN_00312930(void)
{
    unsigned int buf = heap_allocFirstFit64(0x10000);
    file_loadDataSync(g_403d78, buf);
    FUN_001014c8(g_70000060, 0x3ea0, 8, 0x14, 0, 0, 0x100, 0x100);
    FUN_0010cee0(0);
    FUN_001017f0(g_70000060, buf);
    FUN_00101150(0, 0);
    FUN_001014c8(g_70000000, 0x3f20, 1, 2, 0, 0, 8, 2);
    FUN_0010cee0(0);
    FUN_001017f0(g_70000000, (char *)buf + 0x8000);
    FUN_00101150(0, 0);
    pool_freeBlockCoalesce(buf);
}
