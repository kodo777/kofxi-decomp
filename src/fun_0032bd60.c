#include "symbols.h"

extern float rand_gameUnitFloat(void);
extern int obj_scriptRequest(char *obj, unsigned short v);

/* obj_scriptOpJumpAfterRandomFrames 0x32BD60, 176 bytes */
/* desc: Script op that picks a random wait between two bounds when flagged and jumps once the frame counter reaches it. */
int obj_scriptOpJumpAfterRandomFrames(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    unsigned short x = a[1];
    unsigned short y = a[2];
    if (*(unsigned char *)(b + 628) & 2) {
        *(unsigned short *)(b + 574) = x + (int)((float)(y - x) * rand_gameUnitFloat());
    }
    if (*(unsigned short *)(b + 572) >= *(unsigned short *)(b + 574)) {
        obj_scriptRequest(b, v);
    }
    return 3;
}
