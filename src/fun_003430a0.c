#include "symbols.h"
extern void FUN_00260808(char *s, int a, unsigned short *out, int *b);

extern char s_4050b8[];

/* fun_003430a0 0x3430A0, 96 bytes */
/* desc: Queries the smap0 network interface and returns 1 when its two low status flags are both set. */
int net_isInterfaceUp(void)
{
    int v = 2;
    unsigned short r;
    FUN_00260808(s_4050b8, 6, &r, &v);
    if ((r & 1) && (r & 2)) {
        return 1;
    }
    return 0;
}
