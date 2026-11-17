/* NON-MATCHING best attempt: best 99.5%: re-scored alone after the row split 2026-11-17 */
#include "symbols.h"

typedef int (*Fn194)(int, int, int);
extern unsigned char D_365BC0[];
extern Fn194 D_365EA0[];
extern char *g_9bd148;

short FUN_00194e10(int a, int b, unsigned char c)
{
    return D_365EA0[D_365BC0[c]](a, b, c);
}
