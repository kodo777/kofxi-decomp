/* NON-MATCHING best attempt: best 91.2%: loop bodies match with SlotSide struct (slot[3] at 0x78); target has beq a0,1 + nop + b else with else-block lui t0 hoisted into delay slot, ours emits bne to else and hoists nothing. Tried != 1 swap (5.8%), two separate ifs (88.2%), local base pointer (81.6%) */
#include "symbols.h"

typedef struct SlotInner { unsigned char pad[0x498]; unsigned int flags; } SlotInner;
typedef struct SlotObj { unsigned char pad[0x10]; SlotInner *inner; } SlotObj;
typedef struct SlotSide { unsigned char pad[0x78]; SlotObj *slot[3]; unsigned char pad2[0x248 - 0x84]; } SlotSide;

#define SIDES ((SlotSide *)g_sides)

/* FUN_00156450 0x156450, 208 bytes */
void FUN_00156450(unsigned char arg0)
{
    int i, j;
    if (arg0 == 1) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                if (SIDES[i].slot[j] != 0) {
                    SIDES[i].slot[j]->inner->flags &= ~0x100;
                }
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                if (SIDES[i].slot[j] != 0) {
                    SIDES[i].slot[j]->inner->flags |= 0x100;
                }
            }
        }
    }
}
