#include "symbols.h"

typedef struct {
    short x;
    short y;
    char pad[136];
    unsigned char fl;
} Pos146130;

extern Pos146130 *FUN_00142270(char *obj);
extern void bullet_updateHoming(char *obj, int b);

/* FUN_00146130 0x146130, 368 bytes */
#pragma push
#pragma opt_propagation off
int FUN_00146130(int unused, char *obj, int b)
{
    Pos146130 *p = FUN_00142270(obj);
    unsigned char fl = p->fl;
    short x = p->x;
    short y = p->y;
    if (fl & 2)
        x += *(short *)(obj + 132) * *(float *)(obj + 144);
    else
        x -= *(short *)(obj + 132) * *(float *)(obj + 144);
    if (fl & 1)
        y += *(short *)(obj + 134) * *(float *)(obj + 148);
    else
        y -= *(short *)(obj + 134) * *(float *)(obj + 148);
    *(short *)(obj + 136) = x;
    *(short *)(obj + 138) = y;
    bullet_updateHoming(obj, b);
    return 0;
}
#pragma pop
