#include "symbols.h"
#include "scene.h"

extern unsigned char *g_9b4108;
int pad_getSlotInput(int, int);
int net_getResultButtons(int);

/* result_pickWinQuoteId 0x15EAA0, 608 bytes */
/* desc: Picks a message id for a character pair, with a button override and a random fallback among eight. */
short result_pickWinQuoteId(unsigned int side, unsigned char key, unsigned char dir, int flag)
{
    short base = 0;
    int bits = -1;
    int found;
    unsigned char *p = g_9b4108;
    short r = bits;
    unsigned char c;
    unsigned char e;
    unsigned int v;
    found = 0;

    if (key == 45) {
        int o = ((side > 0) ^ 1) * 0x248;
        if (*((unsigned char *)&g_sides[0].member[0].m01 + o) == 13) dir = 13;
        if (*((unsigned char *)&g_sides[0].member[1].m01 + o) == 13) dir = 13;
        if (*((unsigned char *)&g_sides[0].member[2].m01 + o) == 13) dir = 13;
    }
    if (dir == 47) dir = 30;
    if (flag) {
        r = 506;
    } else {
        c = *p;
        while (c != 255) {
            if (c == key) { found = 1; break; }
            p += 4;
            c = *p;
        }
        if (found && c == key) {
            do {
                e = p[1];
                if (e == dir) { r = *(short *)(p + 2); break; }
                if (e == 255) base = *(short *)(p + 2);
                p += 4;
            } while (*p == key);
        }
        if (key != 39) {
            unsigned int t;
            v = (unsigned short)pad_getSlotInput(side, 1);
            if (g_gameMode == 13) v = (unsigned short)net_getResultButtons(v);
            t = (unsigned short)v;
            if (t & 0xf00) {
                if (t & 0x100) bits = 0;
                else if (t & 0x200) bits = 1;
                else if (t & 0x400) bits = 2;
                else if (t & 0x800) bits = 3;
                if (t & 0x1000) bits += 4;
                r = base + bits;
            }
            if (r == -1) {
                r = 8.0f * rand_unitFloat() + base;
            }
        }
    }
    return r;
}
