#include "symbols.h"

extern char *FUN_0018d800();
extern unsigned short FUN_0018ade0(unsigned int arg);
extern int side_setH12(unsigned int a, unsigned short v);

/* FUN_0017fe30 0x17FE30, 160 bytes */
short FUN_0017fe30(Actor *obj, int unused, unsigned char idx, short *out)
{
    short *e = (short *)(FUN_0018d800(obj->hea) + idx * 6);
    unsigned short f = *out = e[0];
    side_setH12(obj->id, ((unsigned short)(FUN_0018ade0(obj->id) | 0x10)) & 0xdfdf);
    if ((unsigned short)f & 0x80)
        return -1;
    return e[1];
}
