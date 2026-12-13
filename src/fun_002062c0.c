#include "symbols.h"
#include "menuctx.h"

extern char D_9BF240[]; /* 0x9BF240 */
int FUN_00127088(char *a, char *b, int n); /* 0x127088: compares n bytes (0: equal) */

/* FUN_002062c0 0x2062C0, 48 bytes */
int FUN_002062c0(int idx)
{
    return FUN_00127088((char *)g_menuCtx->buf8E, D_9BF240 + idx * 1024, 1024);
}
