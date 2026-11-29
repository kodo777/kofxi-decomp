#include "symbols.h"

extern char *side_getMemberExtraWork(int a, int b);

/* FUN_00145040 0x145040, 128 bytes */
int FUN_00145040(unsigned char *a, char *b)
{
    if (((unsigned char *)b)[0x438] & 2) {
        unsigned short s = *(unsigned short *)(a + 2);
        char *r = side_getMemberExtraWork(*(int *)(b + 0xdc), a[0]);
        *(unsigned short *)(r + 0xf2) = s;
    }
    return 2;
}

int FUN_00145090(void *unused, char *b)
{
    return (*(int *)(b + 0xdc) & 0x1e73c00) ? 32 : 0;
}
