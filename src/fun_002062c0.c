#include "symbols.h"

extern char *g_1c09bf8; /* 0x1C09BF8 */
extern char D_9BF240[]; /* 0x9BF240 */
void FUN_00127088(char *dst, char *src, int n); /* 0x127088 */

/* FUN_002062c0 0x2062C0, 48 bytes */
void FUN_002062c0(int idx)
{
    FUN_00127088(g_1c09bf8 + 0x8E, D_9BF240 + idx * 1024, 1024);
}
