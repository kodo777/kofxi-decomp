#include "symbols.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

/* crash_unalignedStore 0x19F270, 16 bytes */
void crash_unalignedStore(void)
{
    ((Unal *)0)->v = 1;
}
