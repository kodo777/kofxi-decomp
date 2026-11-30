#include "symbols.h"

extern int FUN_001a4370(void);

/* FUN_0018e750 0x18E750, 80 bytes */
int FUN_0018e750(void *a)
{
    int r = heap_allocFirstFit64(FUN_001a4370());
    file_loadDataSync(a, r);
    return r;
}
