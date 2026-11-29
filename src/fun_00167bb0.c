#include "symbols.h"

extern char *side_getPointActor(int p);

/* FUN_00167bb0 0x167BB0, 144 bytes */
int FUN_00167bb0(char *a, char *b)
{
    int r = 0;
    char *p = side_getPointActor(*(int *)(a + 220));
    switch (*(unsigned char *)(b + 38)) {
    case 0:
        if (!(*(int *)(p + 1168) & 0x2000)) r = 1;
        break;
    case 1:
        if (*(int *)(p + 1168) & 0x2000) r = 1;
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}
