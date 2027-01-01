#include "symbols.h"
#include "scene.h"

extern void actor_setColorEffect(void *a, int b, int c);
extern int actor_getMoveCancelClass(unsigned short a, unsigned char b, unsigned short c, unsigned short d, unsigned int e);

/* actor_applyCmdStartEffects 0x167F60, 336 bytes */
/* desc: Applies colour effects and side or actor flags when a stored command starts. */
void actor_applyCmdStartEffects(char *a)
{
    unsigned int s0 = (*(unsigned int *)(a + 0xdc) & 0xc) >> 2;
    unsigned short s1 = *(unsigned short *)(a + 0x3ba);
    int r;

    if (*(unsigned char *)(a + 0x3c2) < 2) {
        if (*(unsigned short *)(a + 0x3be) & 0x180) {
            actor_setColorEffect(a, 1, 8);
        }
        r = actor_getMoveCancelClass(*(unsigned short *)(a + 0xea), *(unsigned char *)(a + 0xf7),
                         *(unsigned short *)(a + 0xec), s1, *(unsigned int *)(a + 0xf8)) & 0xff;
        if (r & 1) {
            g_sides[s0].flags0c |= 8;
            actor_setColorEffect(a, 3, 8);
        } else if (r & 2) {
            g_sides[s0].flags0c |= 0x10;
            actor_setColorEffect(a, 3, 8);
        } else if (r & 4) {
            actor_setColorEffect(a, 1, 8);
            *(unsigned int *)(a + 0x498) |= 0x80000000;
        }
    }
}
