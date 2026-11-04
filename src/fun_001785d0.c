#include "symbols.h"

typedef struct {
    char *p;
    short a;
    short b;
    short c;
    short d;
} Tmp785d0;

/* FUN_001785d0 0x1785D0, 160 bytes */
void FUN_001785d0(char *obj, int b, short c)
{
    Tmp785d0 t;
    Tmp785d0 *q = &t;

    if (*(unsigned short *)(obj + 0x16) != 0) {
        FUN_0019f330(*(unsigned char *)(obj + 0x18));
        q->p = obj + *(int *)(obj + 8);
        q->a = *(unsigned char *)(obj + 0x18);
        q->b = (unsigned char)b;
        q->c = c;
        q->d = *(unsigned short *)(obj + 0x16);
        FUN_0019f320(q->b << 4, q->d, q->p);
    }
}
