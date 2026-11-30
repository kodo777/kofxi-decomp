#include "symbols.h"

/* actor_retargetCmdSlots 0x168240, 64 bytes */
/* desc: Replaces the current animation id with a new one in both command slots that reference it. */
void actor_retargetCmdSlots(char *obj, unsigned short val)
{
    int i = 0;
    char *p = obj;

    do {
        if (*(unsigned short *)(p + 0x3ba) == *(unsigned short *)(obj + 0xec)) {
            *(unsigned short *)(p + 0x3ba) = val;
        }
        i++;
        p += 28;
    } while (i < 2);
}
