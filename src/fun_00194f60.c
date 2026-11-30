#include "symbols.h"
extern char *g_9bd148;

/* desc: Box check handler that rejects kinds 15-27 or when bit 0x02 of the current box data byte 0x8C is set. */
int actor_boxCheckFlag02(int a, unsigned char b)
{
    if ((unsigned char)(b - 15) > 12) {
        if (!(((unsigned char *)g_9bd148)[0x8c] & 0x2))
            return 0;
    }
    return -1;
}
