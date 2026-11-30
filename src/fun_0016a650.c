#include "symbols.h"

extern void actor_loadCharCmdEntry(int a, int b, unsigned short *out);

/* fun_0016a650 0x16A650, 96 bytes */
/* desc: Loads a character command record and returns the field selected by mode. */
unsigned short com_getCharCmdInputField(int unused, int a, int b, int mode)
{
    unsigned short buf[24];

    actor_loadCharCmdEntry(a, b, buf);
    switch (mode) {
    case 1:
        return buf[5];
    case 0:
        return buf[4];
    case 2:
        return buf[0];
    default:
        return 0;
    }
}
