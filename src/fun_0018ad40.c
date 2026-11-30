#include "symbols.h"
extern int *side_getOpponentPointTask(int a);

/* actor_getOpponentDistanceX 0x18AD40, 160 bytes */
/* desc: Returns the absolute X distance between a member and the opponent's point actor. */
unsigned short actor_getOpponentDistanceX(int a)
{
    int *p = side_getMemberTask(a);
    int *q = side_getOpponentPointTask(a);
    unsigned short r = (unsigned short)math_fabsf((float)(*(short *)p[4] - *(short *)q[4]));
    return r;
}
