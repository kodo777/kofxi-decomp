#include "symbols.h"
#include "buttons.h"
extern void pad_feedSlotCommand(int a, int b, int c, int d);

/* com_startButtonOp 0x1408F0, 448 bytes */
/* desc: Script op setup that clears the input for operand 0, or else inputs one of five buttons, with or without direction code 6. */
void com_startButtonOp(int a, char *b)
{
    int s2;
    int s0;
    int r;
    if (*(int *)(b + 0x214) != 0) {
        s2 = actor_getPadSlot(*(int *)(b + 0xdc));
        if (a == 0) {
            *(int *)(b + 0x23c) |= 0x20000;
            *(short *)(b + 0x24c) = 0;
            *(short *)(b + 0x248) = 0;
            *(short *)(b + 0x24a) = 0;
        } else {
            r = (a - 1) % 5;
            if ((a - 1) / 5 != 0) {
                s0 = 6;
            } else {
                s0 = 0;
            }
            *(int *)(b + 0x23c) |= 0x20000;
            *(short *)(b + 0x24c) = 0;
            *(short *)(b + 0x22a) = *(short *)(b + 0x228);
            *(short *)(b + 0x228) = 0;
            pad_feedSlotCommand(s2, s0, 0, 1);
            switch (r) {
            case 0:
                pad_feedSlotCommand(s2, s0, BTN_A, 1);
                break;
            case 1:
                pad_feedSlotCommand(s2, s0, BTN_B, 1);
                break;
            case 2:
                pad_feedSlotCommand(s2, s0, BTN_C, 1);
                break;
            case 3:
                pad_feedSlotCommand(s2, s0, BTN_D, 1);
                break;
            case 4:
                pad_feedSlotCommand(s2, s0, BTN_E, 1);
                break;
            }
        }
        *(short *)(b + 0x20c) = 2;
        *(int *)(b + 0x214) = 0;
        *(int *)(b + 0x238) = 0;
        *(int *)(b + 0x238) |= 0x200;
    }
    if (*(int *)(b + 0x220) != 0) {
        *(int *)(b + 0x238) = 0;
        *(int *)(b + 0x220) = 0;
    }
}
