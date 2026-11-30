/* NON-MATCHING best attempt: best 98.2%: only reg alloc differs (target q=a1,x=a0,e=v1; ours q=v1,x=a1,e=a0). Tried local x/e/q orders, ternary, if/else, Inner temp */
#include "symbols.h"

typedef struct { short *p; } Inner;
extern Inner *side_getOpponentPointTask(int);

/* FUN_00143500 0x143500, 288 bytes */
int FUN_00143500(char *a, char *b)
{
    short d = (short)(int)((float)(unsigned int)*(unsigned short *)(b + 2) * *(float *)(a + 0x90));
    short x;
    short e;
    short *q = *(short **)((char *)side_getOpponentPointTask(*(int *)(a + 0xdc)) + 0x10);
    if (*(unsigned char *)(a + 0x8c) & 2) {
        x = *(short *)a;
        e = x + d;
    } else {
        x = *(short *)a;
        e = x - d;
    }
    if (e < x) {
        if (*q >= e && x >= *q) return 1;
    } else {
        if (*q >= x && e >= *q) return 1;
    }
    return 0;
}
