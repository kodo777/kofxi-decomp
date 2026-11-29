#include "symbols.h"

extern int com_getScriptWaitFrames(int a);
extern void FUN_00140f50(int a, char *b, int c);

/* FUN_00140b10 0x140B10, 240 bytes */
void FUN_00140b10(int a, char *b)
{
    int r;
    if (*(int *)(b + 0x220) != 0) {
        *(int *)(b + 0x214) = 1;
    }
    if (*(int *)(b + 0x214) != 0) {
        r = com_getScriptWaitFrames(a);
        if (*(int *)(b + 0x238) & 0x10000) {
            *(short *)(b + 0x20c) = r - *(short *)(b + 0x22a);
            *(short *)(b + 0x22a) = *(short *)(b + 0x22a) - (short)r;
            if (*(short *)(b + 0x22a) < 0) {
                *(short *)(b + 0x22a) = 0;
            }
            if (*(short *)(b + 0x22a) == 0) {
                *(int *)(b + 0x238) = 0;
            } else {
                *(int *)(b + 0x238) = *(int *)(b + 0x238) & 0x10000;
            }
        } else {
            *(short *)(b + 0x20c) = r;
            *(int *)(b + 0x238) = 0;
        }
        *(int *)(b + 0x214) = 0;
        *(int *)(b + 0x218) = 1;
        *(int *)(b + 0x220) = 0;
    }
    if (*(short *)(b + 0x20c) >= 0) {
        FUN_00140f50(a, b, 0);
    } else {
        *(short *)(b + 0x20c) = 0;
    }
}
