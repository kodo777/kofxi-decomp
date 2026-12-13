#include "symbols.h"
#include "actor.h"
#include "port.h"

/* actor_dispatchStateCommands 0x168E60, 224 bytes */
/* desc: Picks the command check routine matching the actor's flags490 and state bits and runs it. */
/* void in the original: its caller actor_checkStateCommands reads the v0 the chosen check left (an int or an
   unsigned short, so no single return type compiles to these bytes); the port returns it */
PORT_TYPE(int) actor_dispatchStateCommands(char *a)
{
    int f;
    if (((Actor *)a)->flags490 & 0x2000) {
        PORT_ONLY(return) actor_checkCommandsFlag2000((Actor *)(a));
    } else {
        f = ((Actor *)a)->state;
        if (f & 0x20) {
            PORT_ONLY(return) actor_checkCommandsState20(a);
        } else if (f & 0x1000) {
            PORT_ONLY(return) actor_checkCommandsState1000(a);
        } else if (f & 0x10) {
            PORT_ONLY(return) actor_checkCommandsState10(a);
        } else if (f & 8) {
            PORT_ONLY(return) actor_checkCommandsState8(a);
        } else if (f & 4) {
            PORT_ONLY(return) actor_checkCommandsState4(a);
        } else if (f & 0x380000) {
            PORT_ONLY(return) actor_checkCommandsState380000(a);
        } else {
            PORT_ONLY(return) actor_checkCommandsDefault(a);
        }
    }
}
