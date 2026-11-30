#include "symbols.h"

extern void (*g_flagHandlersB[32])(void *, int); /* 0x3662C0 */
extern int actor_armFlagHandlerEnds(void *, int);
extern int *side_getPointActor(int);

/* actor_tickFlagHandlers 0x184840, 880 bytes */
/* desc: Checks the end conditions of each active flag handler, runs the survivors and clears the expired ones. */
void actor_tickFlagHandlers(int *o)
{
    int i;
    unsigned mask = 0;
    unsigned short *e;
    int bit;
    unsigned short f;
    int t;

    *(unsigned char *)((char *)o + 0xfc) = 0;
    o[0x49c / 4] |= 0x80000;
    o[0x498 / 4] &= 0xDFFFFFFF;
    o[0x49c / 4] &= 0xFC3FFFFF;
    o[0x49c / 4] &= ~0x78;
    array_setS16((short *)((char *)o + 0x28c), 0, 0);
    *(unsigned char *)((char *)o + 0x2ac) = 1;
    *(unsigned char *)((char *)o + 0x2b9) = 0xff;
    *(unsigned char *)((char *)o + 0x2d4) = 1;
    *(unsigned char *)((char *)o + 0x2e1) = 0xff;
    *(unsigned char *)((char *)o + 0x2fc) = 1;
    *(unsigned char *)((char *)o + 0x309) = 0xff;
    for (i = 0, e = (unsigned short *)o; i < 32; e += 4, i++) {
        bit = 1 << i;
        if (o[0xf8 / 4] & bit) {
            actor_armFlagHandlerEnds(o, i);
            f = e[0x80];
            e[0x81] = 0;
            if ((f & 1) && (o[0x48c / 4] & 0x8000)) {
                mask |= bit;
                e[0x81] |= 1;
            }
            if (f & 2) {
                t = o[0x270 / 4];
                {
                    unsigned char r = 0;
                    if ((t & 0x600) == 0x600) r = 1;
                    if ((t & 0x3000) == 0x3000) r = 1;
                    if ((t & 0x18000) == 0x18000) r = 1;
                    if ((t & 0xC0000) == 0xC0000) r = 1;
                    if (!r) ((short *)e)[0x82]--;
                }
                if (((short *)e)[0x82] < 0) {
                    mask |= bit;
                    e[0x81] |= 2;
                }
            }
            if ((f & 4) && (f & 8) && (o[0x494 / 4] & 1)) {
                mask |= bit;
                e[0x81] |= 4;
            }
            if ((f & 0x10) && (f & 0x20) && (side_getPointActor(o[0xdc / 4])[0x494 / 4] & 1)) {
                mask |= bit;
                e[0x81] |= 0x10;
            }
            if ((f & 0x200) && (o[0x48c / 4] & 0x20000)) {
                mask |= bit;
                e[0x81] |= 0x200;
            }
            if ((f & 0x40) && (*(unsigned char *)(o + 0x4f0 / 4) & 0x80)) {
                mask |= bit;
                e[0x81] |= 0x40;
            }
            if ((f & 0x80) && (*(unsigned char *)((char *)side_getPointActor(o[0xdc / 4]) + 0x4f0) & 0x80)) {
                mask |= bit;
                e[0x81] |= 0x80;
            }
            if ((f & 0x400) && (g_1d4d918 & 0x10100)) {
                mask |= bit;
                e[0x81] |= 0x400;
            }
            if (!(mask & bit))
                g_flagHandlersB[i](o, (unsigned short)i);
        }
    }
    if (mask)
        obj_clearFlagHandlers(o, mask);
}
