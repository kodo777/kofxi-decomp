#include "symbols.h"

/* side_directorRequestNextPhase 0x17DAC0, 64 bytes */
/* desc: Advances this side's director phase index once and marks the change as pending. */
void side_directorRequestNextPhase(void *p)
{
    unsigned char *e = &g_9bb830[**(unsigned char **)((char *)p + 0x10)];
    if (!(*e & 0x80)) {
        *e = *e + 1;
        *e |= 0x80;
    }
}
