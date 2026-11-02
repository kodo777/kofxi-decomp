#include "symbols.h"

extern char s_3ef788[];
extern char D_9BF240[];
extern int FUN_00127120(char *a, int b, int c);
extern int pool_freeBlockCoalesce(int a);

/* fun_00203c50 0x203C50, 96 bytes */
void FUN_00203c50(void)
{
    int p = heap_allocFirstFit64(0xc800);
    FUN_001a3db0(s_3ef788, p);
    FUN_00127120(D_9BF240, p, 0xc000);
    pool_freeBlockCoalesce(p);
}
