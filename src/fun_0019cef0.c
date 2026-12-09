#include "symbols.h"

/* desc: Fills the indexed entry at actor+0x100 with 0x243 and a duration chosen by g_settings.arcadeMode, sets byte 0xF7 and flag 0x40
 * at 0x498. */
void actor_setEntry100Type243(char *a, unsigned short idx) {
    char *p = (char *)(idx * 8) + (int)a;
    short *q = (short *)(p + 0x104);
    *(short *)(p + 0x100) = 0x243;
    *q = 0x12C;
    if (g_settings.arcadeMode == 0) {
        *q = 0x258;
    }
    *(unsigned char *)(a + 0xF7) = 1;
    *(int *)(a + 0x498) |= 0x40;
}
