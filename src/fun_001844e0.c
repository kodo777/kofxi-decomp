#include "symbols.h"

extern int actor_getOpponentSide(int a);
extern unsigned char actor_findMaxSideLevel(void *a, int b);
extern void actor_startShake(void *a, unsigned short b);
extern void actor_runParamLoader(int a, int b, unsigned short c, unsigned short d, int e);

/* actor_checkReactionMove 0x1844E0, 544 bytes */
/* desc: When the required flags are set, picks a move id by level and group and sets up the actor's movement for it. */
short actor_checkReactionMove(char *p)
{
    short r = -1;
    short t0[64] = {
        0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e,
        0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36,
        0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36,
        0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36,
        0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e,
        0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36,
        0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36,
        0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36
    };
    unsigned short t1[16] = {
        0xf900, 0x6a00, 0xf280, 0x6a00, 0xf280, 0x6a00, 0xf280, 0x6a00,
        0xf900, 0x6a00, 0xf280, 0x6a00, 0xf280, 0x6a00, 0xf280, 0x6a00
    };
    unsigned short t2[8] = { 0, 1, 2, 2, 0, 1, 2, 2 };
    int s;
    unsigned int n;
    int i;

    s = actor_findMaxSideLevel(p, actor_getOpponentSide(*(int *)(p + 0xdc)) & 0xff);
    n = actor_getAnimGroup(p);
    if ((*(int *)(p + 0x494) & 0x1600) == 0x1600 && n < 4) {
        *(unsigned char *)(p + 0x4f1) = 0;
        *(unsigned char *)(p + 0x4f2) = 0;
        *(unsigned char *)(p + 0x4f3) = 0;
        *(unsigned char *)(p + 0x4f4) = 7;
        *(int *)(p + 0x494) &= ~0x1000;
        *(int *)(p + 0x494) &= ~0x6000;
        *(int *)(p + 0x494) |= 0x8000;
        if (n == 0) {
            *(int *)(p + 0x494) |= 0x2000;
            *(unsigned char *)(p + 0x4f1) = 2;
        }
        if (*(int *)(p + 0x48c) & 8) {
            i = (unsigned char)s;
            r = t0[i * 8 + 6];
        } else {
            i = (unsigned char)s;
            r = t0[i * 8 + 2];
        }
        *(unsigned char *)(p + 0x4f2) = 3;
        *(int *)(p + 0x494) |= 0x4000;
        if ((s & 0xff) == 0 || (s & 0xff) == 4) {
            *(unsigned char *)(p + 0x4f3) = 0xb;
        } else {
            *(unsigned char *)(p + 0x4f3) = 0x13;
        }
        actor_startShake(p + 0x5f8, t2[i]);
        actor_runParamLoader(1, 6, t1[i * 2], t1[i * 2 + 1], (int)p);
        actor_runParamLoader(2, 1, 0, 0, (int)p);
    }
    return r;
}
