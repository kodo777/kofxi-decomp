#include "symbols.h"
#include "actor.h"

/* actor_canRequestGuardCancel 0x18ACD0, 112 bytes */
/* desc: Returns 1 if the actor may request a guard cancel: grounded, in no blocking state and with no guard cancel request
 * pending. */
unsigned char actor_canRequestGuardCancel(char *a)
{
    if (g_1d4d918 & 0x10100) {
        return 0;
    }
    if (((Actor *)a)->flags490 & 0x2000) {
        return 0;
    }
    if (((Actor *)a)->state & 0x76000) {
        return 0;
    }
    return ((((Actor *)a)->guardCancelFlags & 0x1F) != 0) ^ 1;
}
