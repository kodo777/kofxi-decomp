#include "symbols.h"

extern unsigned char g_9b4820;
extern void side_directorRequestNextPhase(void *p);

/* side_directorWaitStart 0x17DF10, 96 bytes */
/* desc: Side director phase that waits for a global start flag, marks the side and advances. */
void side_directorWaitStart(void *arg0)
{
    if (g_9b4820 & 1) {
        unsigned char i = **(unsigned char **)((char *)arg0 + 0x10);
        g_sides[i].h12 |= 1;
        side_directorRequestNextPhase(arg0);
    }
}
