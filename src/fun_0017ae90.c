#include "symbols.h"

/* result_cmdSetOwnResFlag2 0x17AE90, 240 bytes: three small functions */
typedef struct B {
    char p0[0xc]; void *p0c; char p10[0xc]; unsigned int i1c; char p20[0x94];
    unsigned short sB4; char pB6[2]; unsigned int iB8;
} B;
extern unsigned char g_9bac60[];

/* desc: Script command that sets flag value 2 on the resource index taken from the object's word at 0x1C. */
short *result_cmdSetOwnResFlag2(short *a, B *b)
{
    unsigned int n = b->i1c >> 12;
    unsigned char *p = g_9bac60;
    n--;
    p[n] |= 2;
    return a + 1;
}

short *func_0017AEC0(short *a)
{
    unsigned char *p = &g_9bac60[a[1] - 1];
    *p |= 1;
    *p &= 0x7f;
    return a + 2;
}

short *func_0017AF00(short *a, B *b)
{
    if (!(b->iB8 & 0x10)) {
        b->sB4 = a[1];
        b->iB8 |= 0x10;
    }
    if (b->sB4 == 1) {
        b->iB8 &= ~0x10;
        b->iB8 |= 4;
        b->p0c = a + 2;
        return a + 2;
    }
    b->sB4--;
    b->iB8 |= 4;
    b->p0c = a;
    return a;
}
