#include "symbols.h"
extern void FUN_0032a250(void *p);

typedef struct S32A {
    char pad0[8];
    unsigned short f8;
    char padA[2];
    unsigned short fC;
    char padE[2];
    unsigned char f10;
    unsigned char f11;
    unsigned char f12;
    unsigned char f13;
} S32A;

/* obj_animStep 0x32A110, 320 bytes */
/* desc: Advances the animation frame timer, moving to the next frame or looping and setting the end flags. */
int obj_animStep(char *a0)
{
    unsigned short fl = *(unsigned short *)(a0 + 300);
    S32A *s = (S32A *)(a0 + 292);
    if (!(fl & 0x200)) {
        if (s->f12 >= s->f13) {
            if (fl & 8) {
                s->f12 = 0;
                s->f10 = 0;
                if (s->fC & 0xC000) {
                    s->f10 = 0;
                    s->f11 = s->f11 + 1;
                }
                s->f8 = s->f8 & 0xFFF7;
                s->f8 = s->f8 | 0x10;
            } else {
                s->f12 = 0;
                s->f10 = s->f10 + 1;
                if (s->fC & 0xC000) {
                    s->f10 = 0;
                    s->f11 = s->f11 + 1;
                }
            }
            s->f8 = s->f8 | 0x20;
            FUN_0032a250(a0);
        }
        s->f12 = s->f12 + 1;
        {
            if ((s->fC & 0xC000) && s->f12 >= s->f13) {
                s->fC |= 0x80;
                if ((s->fC & 0xC000) == 0xC000) {
                    s->f8 |= 0x880;
                }
            } else {
                s->fC &= 0xFF7F;
            }
        }
    }
    return 0;
}
