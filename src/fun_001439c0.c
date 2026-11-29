#include "symbols.h"

extern int fx_createActorEffectTask(unsigned short, unsigned short, unsigned short, short, short, char *);

/* bullet_cmdCreateEffect 0x1439C0, 224 bytes */
/* desc: Script command that creates an effect at a scaled offset when the object's flag 2 is set. */
int bullet_cmdCreateEffect(unsigned short *a0, char *a1)
{
    if (*(unsigned char *)(a1 + 0x438) & 2) {
        short x = (float)(unsigned)a0[3] * *(float *)(a1 + 0x90);
        short y = (float)(unsigned)a0[4] * *(float *)(a1 + 0x94);
        fx_createActorEffectTask(a0[0], a0[1], a0[2], x, y, a1);
    }
    return 5;
}
