#include "symbols.h"

typedef struct S1521d0 {
    unsigned char b0;
    unsigned char pad1;
    unsigned short h2;
    int w4;
    unsigned short h8;
    unsigned short pad_a;
    unsigned short hC;
    unsigned short hE;
    unsigned short h10;
    unsigned char b12, b13, b14, b15, b16, b17, b18, b19, b1A;
    unsigned char pad_b[9];
    unsigned short h24;
} S1521d0;

/* obj_clearPartState 0x1521D0, 80 bytes */
/* desc: Resets the fields of an object's sprite part record to their defaults. */
int obj_clearPartState(S1521d0 *p)
{
    p->b0 = 0;
    p->h2 = 0;
    p->w4 = 0;
    p->h8 = 0xffff;
    p->hC = 0;
    p->hE = 0;
    p->h10 = 0;
    p->b12 = 0;
    p->b13 = 0;
    p->b14 = 0;
    p->b16 = 0;
    p->b17 = 0;
    p->b18 = 0;
    p->b19 = 0;
    p->b1A = 0xff;
    p->h24 = 0;
    return 0;
}
