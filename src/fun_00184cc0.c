#include "symbols.h"

extern int FUN_00189ef0(int i);
extern int FUN_0018a040(int i);
extern void FUN_0013b910(int o);
extern int FUN_00171ab0(int a);
extern void FUN_001726f0(int i);

/* FUN_00184cc0 0x184CC0, 224 bytes */
void FUN_00184cc0(char *a0)
{
    short *q = *(short **)(a0 + 16);
    unsigned char *p = (unsigned char *)FUN_00189ef0(*q);
    char *o;
    if (p == 0) return;
    o = (char *)FUN_0018a040(*q);
    if (o == 0) return;
    if ((*(int *)(o + 220) & 0x200) == 0) return;
    if (g_9ba208 & 0x8000) return;
    switch (p[4 + ((unsigned)(*(int *)(o + 220) & 0x30) >> 4)]) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 10:
    case 11:
    case 12:
    case 13:
        if ((*(int *)(o + 0x49c) & 0x8000100) == 0) {
            FUN_0013b910((int)o);
        }
        FUN_001726f0(FUN_00171ab0(*(int *)(o + 220)));
        break;
    case 1:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    default:
        break;
    }
}
