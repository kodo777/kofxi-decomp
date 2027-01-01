#include "symbols.h"

typedef struct { short *p; } Inner;
extern Inner *side_getOpponentPointTask(int);

/* actor_isOpponentInRangeX 0x143500, 288 bytes */
/* desc: Tests whether the opponent's point actor lies between the actor's X and a facing-relative, scaled distance taken from the
 * script arguments. */
int actor_isOpponentInRangeX(char *a, char *b)
{
    short x;
    short d = (short)(int)((float)(unsigned int)*(unsigned short *)(b + 2) * *(float *)(a + 0x90));
    short *q = *(short **)((char *)side_getOpponentPointTask(*(int *)(a + 0xdc)) + 0x10);
    short e;
    if (*(unsigned char *)(a + 0x8c) & 2) {
        x = *(short *)a;
        e = x + d;
    } else {
        x = *(short *)a;
        e = x - d;
    }
    if (e < x) {
        if (e <= *q && x >= *q) return 1;
    } else {
        if (x <= *q && e >= *q) return 1;
    }
    return 0;
}
