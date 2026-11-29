#include "symbols.h"

extern char *side_getPointActor(int p);

/* com_updateSituationFlags 0x13E9A0, 432 bytes */
/* desc: Collects situation bits for the computer player from its own and its partner object's state flags. */
void com_updateSituationFlags(char *o)
{
    char *t = side_getPointActor(*(int *)(o + 0xdc));
    if (t != 0) {
        if (*(int *)(o + 0x494) & 0x80000) {
            *(int *)(o + 0x238) |= 1;
        }
        if (*(int *)(o + 0x494) & 0x1000000) {
            *(int *)(o + 0x238) |= 0x20000;
        }
        if (*(int *)(t + 0x494) & 0x200) {
            *(int *)(o + 0x238) |= 2;
        }
        if (*(int *)(o + 0x494) & 0x20000) {
            *(int *)(o + 0x238) |= 4;
        }
        if (*(int *)(t + 0x530) & 0x10000) {
            *(int *)(o + 0x238) |= 0x10;
        }
        if (*(int *)(o + 0x498) & 0x20) {
            if (*(unsigned short *)(o + 0x224) != *(unsigned short *)(o + 0xec)) {
                *(int *)(o + 0x23c) &= ~0x1000;
            }
            if (*(int *)(o + 0x23c) & 0x20000) {
                if (*(unsigned short *)(o + 0xec) == *(unsigned short *)(o + 0x24c)
                    || *(unsigned short *)(o + 0x24c) == 0) {
                    if (!(*(int *)(o + 0x23c) & 0x1000)) {
                        *(int *)(o + 0x238) |= 0x4000;
                        *(unsigned short *)(o + 0x224) = *(unsigned short *)(o + 0xec);
                        *(unsigned short *)(o + 0x24c) = 0;
                        *(int *)(o + 0x23c) &= 0xFFFDFFFF;
                    }
                } else if (*(unsigned short *)(o + 0xec) != 0) {
                    if (*(unsigned char *)(o + 0x25f) > 10) {
                        *(int *)(o + 0x208) = 0;
                    }
                    (*(unsigned char *)(o + 0x25f))++;
                }
            }
            *(int *)(o + 0x23c) |= 0x1000;
        } else {
            *(int *)(o + 0x23c) &= ~0x1000;
        }
    }
}
