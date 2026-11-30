#include "symbols.h"

typedef struct { char b[20]; } Ent20;
typedef struct { char b[16]; float f; int pad; } Ent24;
extern Ent24 g_1dc9410[];
extern void director_clearSpriteSlot(Ent24 *p);

/* director_resetSlots 0x322B60, 160 bytes */
/* desc: Clears all director control slots and sprite slots and refills the sprite slot depth ramp. */
void director_resetSlots(void)
{
    int i;
    float f = 1.0f;
    for (i = 0; i < 256; i++) {
        director_clearControlSlot(&((Ent20 *)g_1dcc410)[i]);
    }
    for (i = 0; i < 512; i++) {
        director_clearSpriteSlot(&g_1dc9410[i]);
        g_1dc9410[i].f = f;
        f += 0.01f;
    }
}
