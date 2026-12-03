#include "symbols.h"

typedef struct { short v; short p[3]; } E19ce30;
typedef struct { char pad[0xdc]; unsigned flags; char pad2[0x106 - 0xe0]; E19ce30 e[1]; } O19ce30;

/* actor_tickEntry100CountIfIdBit200 0x19CE30, 96 bytes */
/* desc: Same counter tick as actor_tickEntry100Count, done only when bit 0x200 of the actor word at 0xDC is set. */
void actor_tickEntry100CountIfIdBit200(O19ce30 *obj, unsigned short idx)
{
    short *p;
    if (obj->flags & 0x200) {
        int off = idx << 3;
        p = (short *)((char *)off + (int)obj);
        p = (short *)((char *)p + 0x106);
        if (*p % 8 == 0) {
            *(short *)((char *)obj + 0x4a8) = *(short *)((char *)obj + 0x4a8) + 1;
        }
        *p = *p + 1;
    }
}
