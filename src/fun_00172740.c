#include "symbols.h"
#include "padslot.h"

/* two input records of the pad slot layout (0x22E bytes each) at 0x9B5A30 */
extern PadSlot g_charTbl[2];
extern unsigned short pad_readButtons(int port, int a, int b);
extern unsigned short pad_mapKeyConfigButtons(unsigned char port, unsigned short held);
extern unsigned short practice_drawInputDisplay(int port, unsigned short bits);

/* FUN_00172740 0x172740, 720 bytes */
/* desc: Reads pad port (0 or 1) into its input record in g_charTbl: buttons through the key configuration and the input display in
 * practice, else mapped bit by bit; with a network session only the exchange; then previous/current/pressed/released and the repeat timer. */
void FUN_00172740(int port)
{
    int k;
    int n;
    unsigned short bits;
    PadSlot *p;

    bits = 0;
    if (g_gameMode == 14 && port != 0) {
        return;
    }
    if (port > 1) {
        return;
    }
    k = pad_readButtons(port, 1, 0);
    n = port;
    if (port) {
        n = port;
    }
    p = &g_charTbl[port];
    if (g_sceneId == 0x303) {
        if (g_gameMode == 14) {
            bits = pad_mapKeyConfigButtons(g_9e9480, k);
            bits = practice_drawInputDisplay(g_9e9480, bits);
        } else {
            bits = pad_mapKeyConfigButtons(n, k);
            bits = practice_drawInputDisplay(n, bits);
        }
    } else {
        if (k & 0x10) {
            bits |= 0x1;
        }
        if (k & 0x40) {
            bits |= 0x2;
        }
        if (k & 0x80) {
            bits |= 0x4;
        }
        if (k & 0x20) {
            bits |= 0x8;
        }
        if (k & 0x4000) {
            bits |= 0x200;
        }
        if (k & 0x2000) {
            bits |= 0x800;
        }
        if (k & 0x8000) {
            bits |= 0x100;
        }
        if (k & 0x1000) {
            bits |= 0x400;
        }
        if (k & 0x800) {
            bits |= 0x1000;
        }
        if (k & 0x8) {
            bits |= 0x2000;
        }
        if (k & 0x200) {
            bits |= 0x4000;
        }
        if (k & 0x100) {
            bits |= 0x8000;
        }
    }
    if (g_9e9478 & 0xFE000000) {
        if (g_9e9480 == n) {
            net_exchangeInputFrame(&bits);
        }
        return;
    }
    p->prev = p->cur;
    p->cur = bits;
    p->press = (p->prev ^ p->cur) & p->cur;
    p->rel = (p->prev ^ p->cur) & p->prev;
    p->kind8 = 0;
    if (p->press | p->rel) {
        p->repeatPeriod = 16;
        p->repeatTimer = 0;
    }
    if (p->repeatTimer == 0) {
        p->held = p->cur;
    } else {
        p->held = 0;
    }
}
