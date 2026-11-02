#include "symbols.h"

typedef struct { char pad[100]; unsigned char f64; unsigned char f65; } S204F50;
extern S204F50 *g_1c09bf8; /* 0x1C09BF8 */
extern void FUN_00203960(unsigned char *, unsigned char *, unsigned char *, int, int);
extern void FUN_00204d20(int, int, int);

/* FUN_00204f50 0x204F50, 80 bytes */
void FUN_00204f50(void)
{
    unsigned char a, b, c;
    FUN_00203960(&a, &b, &c, g_1c09bf8->f65, g_1c09bf8->f64 + 1);
    FUN_00204d20(a, b, c);
}
