#include "symbols.h"
#include "port.h"

/* pool_allocSlot9eb900 0x1A49D0, 64 bytes */
int *pool_allocSlot9eb900(void)
{
    int i;
    int *p = (int *)g_9eb900;

    for (i = 0; i < 400; i++, p += 5) {
        if (p[3] == 0)
            return p;
    }
    *(int *)1 = 1;   /* the PS2 takes an address error here and never returns */
    PORT_FIX(__builtin_trap();)
}
