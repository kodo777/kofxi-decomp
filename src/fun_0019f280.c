#include "symbols.h"

/* file_seekStub 0x19F280, 16 bytes */
/* desc: Empty stub called with the pack file handle, 0 and 1 between the header read and the directory read, apparently a
 * rewind/seek. */
void file_seekStub(void)
{
}
