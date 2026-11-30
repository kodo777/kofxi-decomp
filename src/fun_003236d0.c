#include "symbols.h"

typedef struct { char pad[0xD4]; unsigned short fD4; } In24;
typedef struct { char pad[0xC]; unsigned short fC; } In20;
typedef struct { int a; In24 *p; } H24;
typedef struct { char pad[0x10]; In24 *f10; char pad2[4]; } Ent24;
typedef struct { char pad[0x10]; In20 *f10; } Ent20;
extern Ent24 g_1dc9410[];
extern void director_clearSpriteSlot(Ent24 *p);

/* director_killAllTasks 0x3236D0, 176 bytes */
/* desc: Flags the task of every occupied sprite slot and control slot for removal and clears the slots. */
void director_killAllTasks(void)
{
    int i;
    for (i = 0; i < 512; i++) {
        Ent24 *e = &g_1dc9410[i];
        if (*(void **)e != 0) {
            In24 *t = (*(Ent24 **)e)->f10;
            t->fD4 |= 0x40;
        }
        director_clearSpriteSlot(e);
    }
    for (i = 0; i < 256; i++) {
        Ent20 *e = &((Ent20 *)g_1dcc410)[i];
        if (*(void **)e != 0) {
            In20 *t = (*(Ent20 **)e)->f10;
            t->fC |= 0x40;
        }
        director_clearControlSlot(e);
    }
}
