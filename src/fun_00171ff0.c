/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_padSlots g_padSlots_shared_h
#define pad_slotAccessStub pad_slotAccessStub_shared_h
#include "symbols.h"
#undef g_padSlots
#undef pad_slotAccessStub
void pad_slotAccessStub(int port);

typedef struct {
    unsigned short x;
    unsigned short y;
} Prec171ff0;
typedef struct {
    unsigned short h00;
    short h02;
    short h04;
    short h06;
    short h08;
    short h0a;
    short h0c;
    short a14[6];
    unsigned short n;
    Prec171ff0 rec[64];
    unsigned short n2;
    Prec171ff0 rec2[64];
    unsigned short h21e;
    unsigned short h220;
    unsigned short h222;
    short a548[4];
    unsigned short h22c;
} Padrec171ff0;
typedef struct {
    unsigned short h00;
    unsigned short h02;
    unsigned short h04;
    unsigned short h06;
    unsigned short h08;
    unsigned short h0a;
    unsigned short h0c;
    unsigned short a14[6];
    unsigned short n;
} Padst171ff0;
extern Padrec171ff0 g_padSlots[8];

/* FUN_00171ff0 0x171FF0, 496 bytes */
/* desc: Pad state of a port `back` frames ago from its 64-entry history: held, previous, pressed and released bits, presses of
 * the last two frames, or one of the other per-port values by `which`. */
unsigned short FUN_00171ff0(int port, int which, int back)
{
    Padst171ff0 st;
    unsigned short cur;
    unsigned short prev;
    Padrec171ff0 *p;
    int i;
    Padst171ff0 t;

    pad_slotAccessStub(port);
    p = &g_padSlots[port];
    cur = (p->n2 - back + 64) % 64;
    prev = (cur + 63) % 64;
    st.h00 = 0;
    st.h02 = p->rec2[prev].y;
    st.h04 = p->rec2[cur].y;
    st.h06 = (st.h02 ^ st.h04) & st.h04;
    st.h08 = (st.h02 ^ st.h04) & st.h02;
    st.h0c = 0;
    for (i = 0; i < 2; i++) {
        cur = (p->n2 - (back + i) + 64) % 64;
        prev = (cur + 63) % 64;
        t.h02 = p->rec2[prev].y;
        t.h04 = p->rec2[cur].y;
        t.h06 = (t.h02 ^ t.h04) & t.h04;
        if (i == 0 && t.h06 == 0) {
            break;
        }
        st.h0c |= t.h06;
    }
    switch (which) {
    case 0:
        return st.h02;
    case 1:
        return st.h04;
    case 2:
        return st.h06;
    case 3:
        return st.h08;
    case 4:
        return st.h00;
    case 5:
        return p->h21e;
    case 6:
        return 0;
    case 7:
        return st.h0a;
    case 8:
        return st.h0c;
    default:
        return 0;
    }
}
