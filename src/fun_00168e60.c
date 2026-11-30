#include "symbols.h"
#include "actor.h"

/* actor_dispatchStateCommands 0x168E60, 224 bytes */
/* desc: Picks the command check routine matching the actor's flags490 and state bits and runs it. */
void actor_dispatchStateCommands(char *a)
{
    int f;
    if (((Actor *)a)->flags490 & 0x2000) {
        actor_checkCommandsFlag2000((Actor *)(a));
    } else {
        f = ((Actor *)a)->state;
        if (f & 0x20) {
            actor_checkCommandsState20(a);
        } else if (f & 0x1000) {
            actor_checkCommandsState1000(a);
        } else if (f & 0x10) {
            actor_checkCommandsState10(a);
        } else if (f & 8) {
            actor_checkCommandsState8(a);
        } else if (f & 4) {
            actor_checkCommandsState4(a);
        } else if (f & 0x380000) {
            actor_checkCommandsState380000(a);
        } else {
            actor_checkCommandsDefault(a);
        }
    }
}
