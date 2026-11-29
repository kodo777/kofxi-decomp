#include "symbols.h"

/* stage_getParamSection 0x152AE0, 48 bytes */
/* desc: Returns a pointer to section idx of the loaded stage parameter block via its u16 offset table, or 0 if not loaded. */
char *stage_getParamSection(unsigned char idx)
{
    char *base = g_92ef88;
    if (base != 0) {
        return base + *(unsigned short *)(base + idx * 2);
    }
    return 0;
}
