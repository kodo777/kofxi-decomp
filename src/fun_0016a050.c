#include "symbols.h"

typedef struct T16a050 {
    char pad00[4];
    unsigned short h04;
    unsigned short h06;
    unsigned short h08;
    char pad0a[4];
    unsigned short h0e;
    char pad10[2];
    unsigned short h12;
    char pad14[0x24 - 0x14];
    unsigned char b24;
    char pad25[0x30 - 0x25];
} T16a050;


extern void actor_loadCharCmdEntry(int a, int b, T16a050 *c);
extern void pad_feedSlotCommand(int a, int b, int c, int d);

/* com_inputCharCommand 0x16A050, 464 bytes */
/* desc: Feeds the pad input for one character command record, either mashing its button or picking one of its allowed buttons at
 * random. */
void com_inputCharCommand(int a0, int a1, int a2)
{
    T16a050 t;
    unsigned short list[6];
    unsigned short bits[6] = {0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000};
    int n = 0;
    int i;
    unsigned short *q;
    unsigned short *p;
    int c;
    actor_loadCharCmdEntry(a1, a2, &t);
    if (t.b24 != 0) {
        pad_feedSlotStep(a0, t.h04, t.h08, 1);
        pad_feedSlotStep(a0, t.h04, 0, 1);
        pad_feedSlotStep(a0, t.h04, t.h08, 1);
        pad_feedSlotStep(a0, t.h04, 0, 1);
        pad_feedSlotStep(a0, t.h04, t.h08, 1);
        pad_feedSlotStep(a0, t.h04, 0, 1);
        pad_feedSlotStep(a0, t.h04, t.h08, 1);
        pad_feedSlotStep(a0, t.h04, 0, 1);
        pad_feedSlotStep(a0, t.h04, t.h08, 1);
    } else {
        if (t.h0e & 2) {
            c = t.h08;
        } else {
            unsigned short m = t.h08;
            unsigned short v;
            for (i = 0, q = bits, p = list;i < 6; i++, q++) {
                v = *q;
                if (m & v) {
                    *p++ = v;
                    n++;
                }
            }
            c = list[(int)(n * rand_unitFloat())];
        }
        pad_feedSlotCommand(a0, t.h04, c, (unsigned short)(t.h12 + 1));
    }
}
