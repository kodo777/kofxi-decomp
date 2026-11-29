#include "symbols.h"

extern void fx_createActorEffectTask(unsigned short a, unsigned short b, unsigned short c, short d, short e, void *p);

/* bullet_cmdCreateRandomEffect 0x147760, 400 bytes */
/* desc: Script command that creates one of two effects at a random position within the stored spawn area. */
int bullet_cmdCreateRandomEffect(unsigned short *a, unsigned char *obj)
{
    unsigned short x[2];
    unsigned short y[2];
    unsigned short z[2];
    int i;
    unsigned int w, h;
    int dx, dy;

    if (obj[0x438] & 2) {
        x[0] = a[0];
        y[0] = a[1];
        z[0] = a[2];
        x[1] = a[3];
        y[1] = a[4];
        z[1] = a[5];
        i = 2.0f * rand_unitFloat();
        w = g_415ccc;
        dx = (int)(2.0f * (w * rand_unitFloat())) - (unsigned short)w;
        h = g_415cce;
        dy = (int)(2.0f * (h * rand_unitFloat())) - (unsigned short)h;
        fx_createActorEffectTask(x[i], y[i], z[i], g_415cc8 + dx, g_415cca + dy, obj);
    }
    return 6;
}
