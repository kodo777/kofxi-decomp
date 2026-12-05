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
extern char s_362dd0[];
extern void actor_loadCharCmdEntry(int a, int b, T16a050 *c);
extern unsigned short *file_getGamePlayPack5Entry5(void);
void com_inputCharCommand(int a0, int a1, int a2);
int pad_feedSlotCommand(int a0, int a1, unsigned short a2, int a3);
int pad_feedSlotStep(int a0, int idx, unsigned short flags, int x);
int pad_appendInputScript(PadSlot *p, unsigned short *q, int flag);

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
    unsigned short c;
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
/* desc: Feeds a simulated motion plus buttons into a pad slot, using an input script from the gameplay file for ids from 0x23. */
int pad_feedSlotCommand(int a0, int a1, unsigned short a2, int a3)
{
  unsigned short *t;
  unsigned short *p;
  int i;
  if (a1 < 0x23)
  {
    pad_feedSlotStep(a0, a1, a2 & 0x3f00, a3);
    return 0;
  }
  t = file_getGamePlayPack5Entry5();
  i = a1;
  i = i - 0x23;
  if ((*t) <= i)
  {
    return 0;
  }
  p = t + ((unsigned short) (((unsigned) t[i + 1]) >> 1));
  pad_appendInputScript(&g_padSlots[a0], p, 0);
  pad_feedSlotStep(a0, 0, a2 & 0x3f00, a3);
  return 0;
}
/* pad_feedSlotStep 0x16A310, 192 bytes */
/* desc: Converts a direction index to direction bits, merges the buttons and writes that input to the pad slot. */
int pad_feedSlotStep(int a0, int idx, unsigned short flags, int x)
{
    short t[32];
    short *src = (short *)&g_tbl_3630a0;
    short *dst = t;
    int i;
    unsigned short v;
    i = 16;
    do {
        i--;
        dst[0] = src[0];
        dst[1] = src[1];
        src += 2;
        dst += 2;
    } while (i > 0);
    if (idx == 0) {
        v = 0;
    } else if (idx == 1) {
        v = 0;
    } else if (idx < 18) {
        v = t[idx - 2];
    } else if (idx == 18) {
        v = 1;
    } else {
        v = t[idx - 3];
    }
    FUN_00173330(a0, (unsigned short)((flags & 0x3f00) | v), x);
    return 1;
}
/* pad_appendInputScript 0x16A3D0, 640 bytes */
/* desc: Appends the entries of an input script to a slot's two input ring buffers, recursing once for a marked entry. */
int pad_appendInputScript(PadSlot *p, unsigned short *q, int flag)
{
    int n = *q++;
    unsigned short s0 = p->head + n;
    unsigned short s6 = p->head2 + n;
    int i = 0;
    if (n > 0) {
        do {
            unsigned short v = q[0];
            unsigned short m = q[2];
            unsigned short idx = (v & 0xfe0) >> 5;
            int t;
            q += 3;
            if (!(unsigned short)(v & 0x4000)) {
                unsigned short x;
                int k1 = (s0 - i + 64) % 64;
                int k2 = (s6 - i + 64) % 64;
                if (m & 1) x = 1;
                else if (m & 2) x = 2;
                else if (m & 4) x = 4;
                else if (m & 8) x = 8;
                else if (m & 0x10) x = 5;
                else if (m & 0x20) x = 9;
                else if (m & 0x40) x = 6;
                else if (m & 0x80) x = 10;
                else x = 0;
                if (x & 0xf0) x &= 0xff0f;
                p->hist[k1].input = x;
                t = idx + 1;
                p->hist[k1].frames = t;
                p->head = (p->head + 1) % 64;
                p->hist2[k2].input = x;
                p->hist2[k2].frames = t;
                p->head2 = (p->head2 + 1) % 64;
            } else {
                if (flag) return 0;
                pad_appendInputScript(p, (unsigned short *)s_362dd0, 1);
            }
            i++;
        } while (i < n);
    }
    return 1;
}
