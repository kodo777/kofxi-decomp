#include "symbols.h"

typedef struct SlotInner { unsigned char pad[0x498]; unsigned int flags; } SlotInner;
typedef struct SlotObj { unsigned char pad[0x10]; SlotInner *inner; } SlotObj;
typedef struct SlotSide { unsigned char pad[0x78]; SlotObj *slot[3]; unsigned char pad2[0x248 - 0x84]; } SlotSide;

#define SIDES ((SlotSide *)g_sides)

/* side_setActorsFlag100 0x156450, 208 bytes */
/* desc: Clears (arg 1) or sets (otherwise) flag 0x100 on the actors of all three slots of both sides. */
void side_setActorsFlag100(unsigned char arg0)
{
    int i, j;
    switch (arg0) {
    case 1:
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                if (SIDES[i].slot[j] != 0) {
                    SIDES[i].slot[j]->inner->flags &= ~0x100;
                }
            }
        }
        break;
    default:
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                if (SIDES[i].slot[j] != 0) {
                    SIDES[i].slot[j]->inner->flags |= 0x100;
                }
            }
        }
    }
}
