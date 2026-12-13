#include "symbols.h"

extern int file_getDiscFileSize(void *arg);

/* file_loadDataToNewBlock 0x18E750, 80 bytes */
/* desc: Allocates a heap block sized from the disc file, loads the file into it synchronously and returns the block. */
int file_loadDataToNewBlock(void *a)
{
    int r = heap_allocFirstFit64(file_getDiscFileSize(a));
    file_loadDataSync(a, r);
    return r;
}
