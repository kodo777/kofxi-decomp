#include "symbols.h"
#include "port.h"

/* file_bytesToSectorsStub 0x19F560, 16 bytes */
/* desc: Empty stub that result_loadPackDirectory calls with a byte size and shifts the result left by 11, i.e. a bytes-
 * to-2048-byte-sectors conversion. */
int file_bytesToSectorsStub(int n)
{
    /* the PS2 returns whatever v0 holds (at result_loadPackDirectory's first call: the pack handle); that path is dead
       there (file_openPackHandle faults in crash_unalignedStore), so the port returns the conversion the name describes */
    PORT_RETURN((n + 2047) >> 11)
}
