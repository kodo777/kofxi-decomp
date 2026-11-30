#include "symbols.h"

/* side_getPartnerCallType 0x185400, 32 bytes */
/* desc: Returns the type nibble of a partner call request from flag 0x800000. */
int side_getPartnerCallType(char *arg0)
{
    if (!(*(int *)(arg0 + 0x498) & 0x800000)) {
        return 0x10;
    }
    return 0;
}
