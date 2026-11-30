#include "symbols.h"
extern void pad_feedSlotCommand(int a, int b, int c, int d);

typedef struct Obj140580 {
    char  pad000[0x20c];
    short s20c;
    char  pad20e[0x214 - 0x20e];
    int   i214;
    char  pad218[0x220 - 0x218];
    int   i220;
    char  pad224[0x228 - 0x224];
    short s228;
    short s22a;
    char  pad22c[0x238 - 0x22c];
    int   i238;
    char  pad23c[0x490 - 0x23c];
    int   flags490;
} Obj140580;

/* com_inputAttackButton 0x140580, 448 bytes */
/* desc: Issues the button and stance input combination selected by the operand for an attack. */
void com_inputAttackButton(int n, Obj140580 *o)
{
    int s1 = actor_getPadSlot(*(int *)((char *)o + 0xdc));
    int q = n / 3;
    int s0;
    switch (n % 3) {
    case 0: s0 = 2; break;
    case 1: s0 = 3; break;
    case 2: s0 = 9; break;
    }
    if (o->i214 != 0 && !(o->flags490 & 0x2000)) {
        short v = 6;
        switch (q) {
        case 0:
        case 1:
            pad_feedSlotCommand(s1, 0, 0, 1);
            pad_feedSlotCommand(s1, s0, 0, 1);
            o->i238 = 0;
            break;
        case 2:
        case 3:
            pad_feedSlotCommand(s1, 0, 0, 1);
            pad_feedSlotCommand(s1, 0x30, 0, 1);
            pad_feedSlotCommand(s1, s0, 0, 1);
            break;
        }
        o->s20c = v;
        o->i214 = 0;
        o->i220 = 0;
        o->s22a = o->s228;
        o->s228 = 0;
        return;
    }
    if (q == 0 || q == 3) {
        pad_feedSlotCommand(s1, 0, 0, 1);
        pad_feedSlotCommand(s1, s0, 0, 1);
    }
}
