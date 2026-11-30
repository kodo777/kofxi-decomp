#include "symbols.h"

typedef struct { short a, b; } P;
typedef struct { P p[8]; } Tbl;
extern Tbl g_tbl_363010;
extern Tbl g_tbl_363030;
extern unsigned short pad_getSlotInput(int a, int b);

/* pad_checkSlotDirCode 0x166EB0, 368 bytes: the two 32-byte tables are copied with an explicit pair loop (8 x {short,short}),
   which CW keeps rolled; a struct assignment gives lq/sq and a short-array for loop gets unrolled */
/* desc: Tests the pad slot's current direction against a numbered direction condition. */
int pad_checkSlotDirCode(int a, unsigned char k, int f)
{
    Tbl ta, tb;
    unsigned short v;
    {
        P *s = g_tbl_363010.p, *d = ta.p; int n = 8;
        do { *d++ = *s++; } while (--n > 0);
    }
    {
        P *s = g_tbl_363030.p, *d = tb.p; int n = 8;
        do { *d++ = *s++; } while (--n > 0);
    }
    if (f != 0) v = pad_getSlotInput(a, 2) & 0xFF;
    else v = pad_getSlotInput(a, 1) & 0xFF;
    if (k == 0) return 1;
    if (k == 1) {
        if (v == 0) return 1;
    } else if (k < 18) {
        unsigned short *pa = (unsigned short *)&ta;
        unsigned short *pb = (unsigned short *)&tb;
        if (pb[v & 0xF] & pa[k - 2]) return 1;
    } else if (k == 18) {
        if (v) return 1;
    } else {
        if (((unsigned short *)&tb)[v & 0xF] & ~((unsigned short *)&tb)[k - 3]) return 1;
    }
    return 0;
}
