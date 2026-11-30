#include "symbols.h"

typedef struct Obj {
    char pad[0x540];
    unsigned char nA;
    char padA[3];
    int (*fnA[6])(struct Obj *);
    unsigned char nB;
    char padB[3];
    int (*fnB[6])(struct Obj *);
} Obj;

/* actor_runBranchCallbacks 0x182C60, 224 bytes */
/* desc: Calls one of the two branch callback lists and returns 1 as soon as a callback succeeds. */
int actor_runBranchCallbacks(Obj *o, int mode)
{
    int i;
    switch ((unsigned char)mode) {
    case 1:
        for (i = 0; i < o->nB; i++) {
            if (o->fnB[i](o))
                return 1;
        }
        break;
    default:
        for (i = 0; i < o->nA; i++) {
            if (o->fnA[i](o))
                return 1;
        }
        break;
    }
    return 0;
}
