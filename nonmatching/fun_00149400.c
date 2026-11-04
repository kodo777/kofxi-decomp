/* NON-MATCHING best attempt: best 91.6%: arg loads match (x=a[1],y=a[2] hoisted before a[0] test); target has dead 'move t0,a1' in beqz delay slot and ld ra in b delay slot; ours uses beqzl. Tried locals, register p, dead store p=0 */
#include "symbols.h"

extern int FUN_00160f80(int a, int b, unsigned short x, unsigned short y);

/* FUN_00149400 0x149400, 96 bytes */
int FUN_00149400(unsigned short *a, unsigned char *b)
{
    register unsigned char *p = b;
    if (p[1080] & 2) {
        unsigned short x = a[1];
        unsigned short y = a[2];
        if (a[0] != 0) {
            FUN_00160f80(2, 6, x, y);
        } else {
            FUN_00160f80(1, 6, x, y);
        }
        p = 0;
    }
    return 3;
}
