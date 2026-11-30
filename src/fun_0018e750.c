#include "symbols.h"

extern int file_getDiscFileSize(void);

/* FUN_0018e750 0x18E750, 80 bytes */
int FUN_0018e750(void *a)
{
    int r = heap_allocFirstFit64(file_getDiscFileSize());
    file_loadDataSync(a, r);
    return r;
}
