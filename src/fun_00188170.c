#include "symbols.h"

extern char *FUN_00189ec0(int v);
extern short actor_checkMove148Allowed(char *a);
extern short FUN_001601a0(char *p);

/* actor_checkMove148 0x188170, 176 bytes */
/* desc: State check that returns move 148 when the current animation ends and the side flags allow it. */
int actor_checkMove148(char *a)
{
    unsigned char *p = (unsigned char *)FUN_00189ec0(*(int *)(a + 220));
    if (actor_checkMove148Allowed(a) != 0) {
        return -1;
    }
    if (p[22] & 1) {
        if (p[22] & 2) {
            a[246] = 6;
            return -1;
        }
    }
    if (FUN_001601a0(a + 616) == 0) {
        return -1;
    }
    a[246] = 6;
    return 148;
}
