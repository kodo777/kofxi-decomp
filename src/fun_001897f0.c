#include "symbols.h"

extern void array_setS16(short *arr, int idx, short val);
extern void actor_clearColorEffect(unsigned char *p);

/* actor_updateColorEffect 0x1897F0, 416 bytes */
/* desc: Applies the colour effect code selected at +0x4f8 and counts down its timer, clearing it on expiry. */
void actor_updateColorEffect(Actor *p)
{
    switch (p->colorEffectId) {
    case 1:
        array_setS16((short *)(((unsigned char *)p) + 0x28c), 2, 24);
        break;
    case 2:
        array_setS16((short *)(((unsigned char *)p) + 0x28c), 2, 25);
        break;
    case 3:
        array_setS16((short *)(((unsigned char *)p) + 0x28c), 2, 26);
        break;
    case 4:
        array_setS16((short *)(((unsigned char *)p) + 0x28c), 2, 27);
        break;
    case 5:
        array_setS16((short *)(((unsigned char *)p) + 0x28c), 2, 29);
        break;
    case 6:
        array_setS16((short *)(((unsigned char *)p) + 0x28c), 2, 28);
        break;
    case 7:
        array_setS16((short *)(((unsigned char *)p) + 0x28c), 2, 34);
        break;
    case 8:
        array_setS16((short *)(((unsigned char *)p) + 0x28c), 2, 35);
        break;
    case 9:
        array_setS16((short *)(((unsigned char *)p) + 0x28c), 2, 36);
        break;
    case 10:
        array_setS16((short *)(((unsigned char *)p) + 0x28c), 2, 37);
        break;
    case 11:
        array_setS16((short *)(((unsigned char *)p) + 0x28c), 2, 38);
        break;
    case 12:
        array_setS16((short *)(((unsigned char *)p) + 0x28c), 2, 39);
        break;
    case 0:
        array_setS16((short *)(((unsigned char *)p) + 0x28c), 2, 0);
        break;
    }
    if (p->colorEffectTimer != 0) {
        p->colorEffectTimer = p->colorEffectTimer - 1;
    } else {
        actor_clearColorEffect(((unsigned char *)p));
    }
}
