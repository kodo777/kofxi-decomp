#include "symbols.h"
#include "buttons.h"
extern void pad_feedSlotCommand(int a, int b, int c, int d);

/* com_inputComboCommand 0x140750, 416 bytes */
/* desc: Inputs the direction and button combination selected by the operand when a new op is pending, then resets the op timers. */
void com_inputComboCommand(unsigned int n, char *b)
{
    int r = actor_getPadSlot(*(int *)(b + 0xdc));
    if (*(int *)(b + 0x214) != 0) {
        *(int *)(b + 0x23c) |= 0x20000;
        *(short *)(b + 0x24c) = 0;
        *(short *)(b + 0x22a) = *(short *)(b + 0x228);
        *(short *)(b + 0x228) = 0;
        pad_feedSlotCommand(r, 0, 0, 1);
        switch (n) {
        case 0: pad_feedSlotCommand(r, 4, BTN_C, 1); break;
        case 1: pad_feedSlotCommand(r, 4, BTN_D, 1); break;
        case 2: pad_feedSlotCommand(r, 0, BTN_F, 1); break;
        case 3:
        case 6: pad_feedSlotCommand(r, 4, BTN_AB, 1); break;
        case 4:
        case 7: pad_feedSlotCommand(r, 8, BTN_AB, 1); break;
        case 5:
        case 8: pad_feedSlotCommand(r, 0, BTN_E, 1); break;
        case 9: pad_feedSlotCommand(r, 0, BTN_AC, 1); break;
        case 10: pad_feedSlotCommand(r, 0, BTN_BD, 1); break;
        }
        *(short *)(b + 0x20c) = 2;
        *(int *)(b + 0x214) = 0;
        *(int *)(b + 0x238) = 0;
    }
    if (*(int *)(b + 0x220) != 0) {
        *(int *)(b + 0x238) = 0;
        *(int *)(b + 0x220) = 0;
    }
}
