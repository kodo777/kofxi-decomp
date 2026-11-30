#include "symbols.h"

/* file_cancelUnpack 0x1986B0, 48 bytes */
/* desc: requests the unpack task to abort and marks unpacking as finished */
void file_cancelUnpack(void)
{
    g_9bd4b0 = 1;
    g_9baf65 |= 1;
}
