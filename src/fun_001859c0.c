#include "symbols.h"

/* side_getShiftRequestMember 0x1859C0, 32 bytes */
/* desc: Returns which partner, 0 or 1, the shift request bits name. */
int side_getShiftRequestMember(char *p)
{
    return ((*(unsigned int *)(p + 0x498) & 0x2A8000) != 0) ^ 1;
}
