#include "symbols.h"

/* fun_00180e00 0x180E00, 96 bytes */
/* desc: For character 0x26 spawns an effect on contact when flagged, then clears the byte at +0xf7. */
void actor_handleChar26Contact(char *p, unsigned char flag)
{
    if (*(unsigned short *)(p + 0xea) == 0x26) {
        if (flag == 1) {
            fx_runCommand(0xe0, side_getMemberTask(*(unsigned int *)(p + 0xdc)), 0, 0x78);
        }
    }
    p[0xf7] = 0;
}
