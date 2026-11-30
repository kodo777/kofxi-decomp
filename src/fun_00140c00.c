#include "symbols.h"
extern int com_getCharRangeList(int a, int b, int c, int d);
extern void pad_feedSlotCommand(int a, int b, int c, int d);

/* com_startCommandOp 0x140C00, 464 bytes */
/* desc: Script op setup and update that feeds the command input of the character move selected from the character's list by the
 * operand. */
void com_startCommandOp(char *a, char *b)
{
    int s0;
    int r;
    int s3;
    unsigned char t;

    if (*(int *)(b + 0x220) != 0) {
        *(int *)(b + 0x238) = *(int *)(b + 0x238) & 0x10000;
        *(int *)(b + 0x220) = 0;
        return;
    }
    if ((*(int *)(b + 0x23c) & 0x10000) != 0) {
        return;
    }
    if (*(int *)(b + 0x214) != 0) {
        s0 = actor_getPadSlot(*(int *)(b + 0xdc));
        r = com_getCharRangeList(*(int *)(b + 0xdc), *(unsigned short *)(b + 0xea), *(unsigned char *)(b + 0xf7), 1);
        if (r == 0) {
            return;
        }
        s3 = *(unsigned char *)((char *)r + (int)a) & 0x7f;
        pad_feedSlotCommand(s0, 0, 0, 0x10);
        s3 = s3 & 0xff;
        com_inputCharCommand(s0, *(unsigned short *)(b + 0xea), s3);
        *(short *)(b + 0x24c) = com_getCharCmdInputField(s0, *(unsigned short *)(b + 0xea), s3, 2);
        *(int *)(b + 0x23c) = *(int *)(b + 0x23c) | 0x20000;
        *(int *)(b + 0x214) = 0;
        *(int *)(b + 0x238) = 0;
        *(short *)(b + 0x22a) = *(short *)(b + 0x228);
        *(short *)(b + 0x228) = 0;
        *(short *)(b + 0x248) = 0;
        *(short *)(b + 0x24a) = 0;
        *(short *)(b + 0x20c) = 2;
    } else {
        *(short *)(b + 0x228) = *(short *)(b + 0x228) + 1;
    }
    if ((*(int *)(b + 0x238) & 0x2000) == 0) {
        s0 = actor_getPadSlot(*(int *)(b + 0xdc));
        r = com_getCharRangeList(*(int *)(b + 0xdc), *(unsigned short *)(b + 0xea), *(unsigned char *)(b + 0xf7), 1);
        if (r != 0) {
            t = *(unsigned char *)((char *)r + (int)a);
            s3 = t & 0x7f;
            if ((t >> 7) != 0) {
                if ((*(int *)(b + 0x238) & 0x4000) != 0) {
                    *(int *)(b + 0x238) = *(int *)(b + 0x238) | 0x2000;
                    s3 = s3 & 0xff;
                    *(short *)(b + 0x248) = com_getCharCmdInputField(s0, *(unsigned short *)(b + 0xea), s3, 0);
                    *(short *)(b + 0x24a) = com_getCharCmdInputField(s0, *(unsigned short *)(b + 0xea), s3, 1);
                }
            }
        }
    }
}
