#include "symbols.h"

typedef struct {
    int w0, w4, w8, wC;
    unsigned short h10, h12, h14, h16, h18, h1A, h1C;
    unsigned short pad1E;
    int w20;
    unsigned short tbl[7];
    unsigned short pad32[6];
    unsigned short h3E, h40, h42, h44, h46;
    unsigned char b48;
    unsigned char pad49[3];
    unsigned short h4C, h4E, h50, h52, h54, h56, h58, h5A, h5C, h5E;
    unsigned short h60, h62, h64, h66, h68, h6A, h6C, h6E;
    unsigned short h70, h72, h74, h76, h78, h7A, h7C;
    unsigned short pad7E;
    int w80, w84, w88, w8C;
} Blk141;

/* actor_resetBranchState 0x141A70, 288 bytes */
/* desc: Clears the actor's script branch block at 0x3F0 and sets the pending jump target to 0xFFFF. */
void actor_resetBranchState(Actor *a0)
{
    Blk141 *p = (Blk141 *)(((unsigned char *)a0) + 0x3F0);
    unsigned char i;
    unsigned short *t;

    a0->jumpAnimId = 0xFFFF;
    a0->outcodeBits = 0;
    i = 0;
    do {
        t = &p->tbl[i];
        i += 6;
        t[0] = 0;
        t[1] = 0;
        t[2] = 0;
        t[3] = 0;
        t[4] = 0;
        t[5] = 0;
    } while (i < 7);
    p->tbl[i] = 0;
    p->w20 = 0;
    p->h16 = 0;
    p->h18 = 0;
    p->h1A = 0;
    p->h1C = 0;
    p->b48 = 3;
    p->w8 = 0;
    p->h40 = 0;
    p->h42 = 0;
    p->wC = 0;
    p->w0 = 0;
    p->w4 = 0;
    p->h3E = 0;
    p->h14 = 0;
    p->h10 = 0;
    p->h12 = 0;
    p->h44 = 0;
    p->h46 = 0;
    p->h7C = 0;
    p->h4C = 0;
    p->h4E = 0;
    p->h50 = 0;
    p->h52 = 0;
    p->h54 = 0;
    p->h56 = 0;
    p->h58 = 0;
    p->h5A = 0;
    p->h5C = 0;
    p->h5E = 0;
    p->h60 = 0;
    p->h62 = 0;
    p->h64 = 0;
    p->h66 = 0;
    p->h68 = 0;
    p->h6A = 0;
    p->h6C = 0;
    p->h6E = 0;
    p->h70 = 0;
    p->h72 = 0;
    p->h74 = 0;
    p->h76 = 0;
    p->h78 = 0;
    p->h7A = 0;
    p->w80 = 0;
    p->w84 = 0;
    p->w88 = 0;
    p->w8C = 0;
}
