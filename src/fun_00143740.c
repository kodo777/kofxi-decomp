#include "symbols.h"

typedef struct { short *p; } Inner;
extern Inner *side_getOpponentPointTask(int);

/* actor_isPastOpponentOffsetX 0x143740, 272 bytes */
/* desc: Tests whether the actor's X distance from the opponent's point actor has passed a signed, scaled limit. */
int actor_isPastOpponentOffsetX(char *a, char *b)
{
    short lim = (short)(int)((float)(unsigned int)*(unsigned short *)(b + 2) * *(float *)(a + 0x90));
    short *q = *(short **)((char *)side_getOpponentPointTask(*(int *)(a + 0xdc)) + 0x10);
    short d;
    if (*(unsigned char *)(a + 0x8c) & 2)
        d = *q - *(short *)a;
    else
        d = *(short *)a - *q;
    if (lim < 0) {
        if (d <= lim) return 1;
    } else {
        if (d >= lim) return 1;
    }
    return 0;
}
