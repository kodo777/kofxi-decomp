#include "symbols.h"

typedef struct Obj {
    char pad0[0x208];
    int f208;
    char pad1[0x214 - 0x20C];
    int f214;
    char pad2[0x220 - 0x218];
    int f220;
    char pad3[0x234 - 0x224];
    unsigned short f234;
} Obj;

extern void com_checkSituationFlagCond(void *a, Obj *b);

/* fun_001418b0 0x1418B0, 96 bytes */
/* desc: Script op completion handler that evaluates a situation flag condition and ends the script if the condition result
 * requires it. */
int com_checkSituationOpDone(int unused, void *a, Obj *o)
{
    com_checkSituationFlagCond(a, o);
    if (o->f220 == 0) {
        o->f214 = 1;
    }
    if (o->f234 != 0) {
        o->f208 = 0;
    }
    return 2;
}
