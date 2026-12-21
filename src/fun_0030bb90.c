#include "symbols.h"

/* FUN_0030bb90 0x30BB90, 176 bytes */
typedef struct {
    float index;
    int unk4;
} Elem30bb90;

typedef struct {
    char pad0[0x118];
    char *unk118;
} Obj30bb90;

typedef struct {
    int w[4];
} Quad30bb90;

void FUN_0030bb90(Obj30bb90 *obj, Elem30bb90 *e, int count)
{
    Quad30bb90 *base = (Quad30bb90 *)obj->unk118;

    while (count--) {
        unsigned int i = e->index;

        e++;
        FUN_00103ac8(&base[i], &g_1d11dd0);
    }
}
