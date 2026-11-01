/* NON-MATCHING best attempt: best 92.1%: do-while with volatile count ptr; remaining: 'move a2,zero' not in blez delay slot and missing nop after n++ pad; for-loop form hoists/duplicates the count lbu */
#include "symbols.h"

/* FUN_0018a520 0x18A520, 272 bytes */
int FUN_0018a520(unsigned char side)
{
    int n = 0;
    if (g_92f35a == 0) {
        int off = side * 0x248;
        if (g_9bdb55[off] > 0) {
            int i = 0;
            char *p = (char *)g_sides + off;
            volatile unsigned char *c = (volatile unsigned char *)p + 5;
            do {
                int *o = *(int **)(p + 0x78);
                if (o != 0 && !(*(unsigned char *)(o[4] + 0x4f0) & 0x80))
                    n++;
                i++;
                p += 4;
            } while (i < *c);
        }
    } else {
        int off = side * 0x248;
        if (g_9bdb55[off] > 0) {
            int i = 0;
            char *p = (char *)g_sides + off;
            volatile unsigned char *c = (volatile unsigned char *)p + 5;
            do {
                if (*(short *)(p + 0x154) >= 0)
                    n++;
                i++;
                p += 0x20;
            } while (i < *c);
        }
    }
    return n;
}
