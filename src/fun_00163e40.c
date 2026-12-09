#include "symbols.h"

extern int crash_unalignedStore(int a, int b);

/* file_openPackHandle 0x163E40, 64 bytes */
/* desc: Sets the g_9b47d0 load flag and returns the handle from the (stubbed) open call, which result_loadPackDirectory then reads
 * its directory sectors through. */
int file_openPackHandle(int a)
{
    int r;
    g_9b47d0 = 1;
    r = crash_unalignedStore(a, 0);
    if (r == 0) {
        return 0;
    }
    return r;
}
