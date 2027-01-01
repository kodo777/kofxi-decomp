#include "symbols.h"
extern int actor_getUnsealedMoveCancel(char *p, int a);
#include "challenge.h"
extern unsigned short pad_getSlotInput(int a, int b);
extern signed char actor_isDirectionMoveBlocked(char *p);
extern int (*D_363EE0[])(char *);
extern int (*D_363F20[])(char *);
extern int (*D_363F60[])(char *);

/* actor_checkDirectionMove 0x1890F0, 496 bytes */
/* desc: Picks a move through a handler table indexed by the held pad direction and returns it if available. */
long actor_checkDirectionMove(char *p)
{
    unsigned short s3 = 0;
    unsigned short s2 = 0;
    long s1 = 0;
    int v;
    int (**tbl)(char *);
    int a;

    if (!(*(volatile unsigned int *)(p + 0x49c) & 0x8000100)) {
        int h = actor_getPadSlot(*(int *)(p + 0xdc));
        s2 = pad_getSlotInput(h, 1);
        s3 = pad_getSlotInput(h, 4);
    }
    if (*(unsigned int *)(p + 0x494) & 1) return -1;
    if (actor_isDirectionMoveBlocked(p) == -1) return -1;
    a = s2;
    v = (unsigned char)s2;
    if (g_gameMode == 7) {
        if ((*(volatile unsigned char *)&g_challenge.b0b) != 0) v = 0;
        if (((*(unsigned int *)(p + 0xdc) & 0xc) >> 2) == g_9e9720
            && ((*(volatile unsigned int *)&g_challenge.flags) & 0x40000000)
            && ((unsigned short)v & 1)) {
            v = (unsigned short)(v & 0xfffe);
        }
    }
    if (*(unsigned int *)(p + 0x48c) & 0x380000) {
        if (!((unsigned short)s3 & 1)) s1 = 2;
        if ((*(unsigned char *)(p + 0x8c) ^ s1) & 2) tbl = D_363F60;
        else tbl = D_363F20;
    } else {
        tbl = D_363EE0;
    }
    s1 = (short)tbl[(unsigned short)v](p);
    if ((*(unsigned int *)(p + 0x48c) & 8) && !(a & 2)) s1 = 6;
    s1 = actor_getUnsealedMoveCancel(p, (unsigned short)s1) ? s1 : -1;
    return s1;
}
