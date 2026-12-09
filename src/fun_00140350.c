#include "symbols.h"
extern int com_isScriptOpInGroup(int a, int i);
extern void pad_feedSlotCommand(int a, int b, int c, int d);

/* desc: Script op setup and update that holds the directional or dash input selected by the operand. */
void com_startMoveOp(int a, char *b)
{
    int r = actor_getPadSlot(*(int *)(b + 0xdc));
    int k = a / 5;
    if (*(int *)(b + 0x214) != 0) {
        if (com_isScriptOpInGroup(*(unsigned char *)(*(int *)(b + 0x208) + 1), 6) != 0) {
            *(short *)(b + 0x20c) = 0;
            *(int *)(b + 0x214) = 0;
            *(int *)(b + 0x238) = 0;
            return;
        }
        switch (k) {
        case 0:
            pad_feedSlotCommand(r, 4, 0, 1);
            break;
        case 1:
            pad_feedSlotCommand(r, 8, 0, 1);
            break;
        case 2:
            if (!(*(int *)(b + 0x48c) & 0x80000) && !(*(int *)(b + 0x48c) & 0x100000) && !(*(int *)(b + 0x48c) & 0x200000))
                pad_feedSlotCommand(r, 35, 0, 1);
            else
                pad_feedSlotCommand(r, 4, 0, 1);
            break;
        case 3:
            if (!(*(int *)(b + 0x48c) & 0x400000))
                pad_feedSlotCommand(r, 36, 0, 1);
            break;
        }
        *(short *)(b + 0x20c) = 1;
        *(int *)(b + 0x214) = 0;
        *(int *)(b + 0x238) = 0;
        *(int *)(b + 0x220) = 0;
        *(short *)(b + 0x22a) = *(short *)(b + 0x228);
        *(short *)(b + 0x228) = 0;
    } else {
        switch (k) {
        case 0:
            pad_feedSlotCommand(r, 4, 0, 1);
            break;
        case 1:
            pad_feedSlotCommand(r, 8, 0, 1);
            break;
        case 2:
            if ((*(int *)(b + 0x48c) & 0x80000) || (*(int *)(b + 0x48c) & 0x100000) || (*(int *)(b + 0x48c) & 0x200000))
                pad_feedSlotCommand(r, 4, 0, 1);
            break;
        }
    }
}
