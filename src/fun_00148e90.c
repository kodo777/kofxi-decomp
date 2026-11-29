#include "divcheck.h"
#include "symbols.h"

extern char *FUN_00189fe0();
extern char *FUN_0018a010();

/* bullet_cmdAddActorValue 0x148E90, 400 bytes */
/* desc: Script command that adds an amount to a selected halfword field of the owner or linked actor, on the first frame, every
 * frame or periodically. */
int bullet_cmdAddActorValue(short *p, char *ctx)
{
    unsigned short type = p[0];
    short b = p[1];
    short c = p[2];
    short d = p[3];
    short go = 0;
    char *r;

    if (p[4]) {
        r = FUN_0018a010(*(int *)(ctx + 0xdc));
    } else {
        r = FUN_00189fe0(*(int *)(ctx + 0xdc));
    }

    switch (c) {
    case 0:
        if (*(unsigned char *)(ctx + 0x438) & 2) {
            go = 1;
        }
        break;
    case 1:
        go = 1;
        break;
    case 2:
        if (*(unsigned short *)(ctx + 0x404) % d == 0) {
            go = 1;
        }
        break;
    }

    if (go) {
        switch (type) {
        case 0: *(short *)(r + 0x4a8) += b; break;
        case 1: *(short *)(r + 0x4b0) += b; break;
        case 2: *(short *)(r + 0x4da) += b; break;
        case 3: *(short *)(r + 0x4c4) += b; break;
        case 4: *(short *)(r + 0x4e0) += b; break;
        case 5: *(short *)(r + 0x4bc) += b; break;
        }
    }
    return 5;
}

