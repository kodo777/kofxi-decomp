#include "symbols.h"

typedef struct { int a; int cnt; unsigned flags; } Slot;
extern Slot g_9baf70[];
extern unsigned char g_9bac60[];
extern short g_3637e0;
extern unsigned short g_9ba7c8;
extern unsigned g_9ba7d8;
extern char result_allocVtransBuffer(unsigned short);
extern void result_loadVtransTexture(Slot *);
extern void result_freeHeapPtr(void *);

/* result_behindVtransTask 0x1779C0, 480 bytes */
/* desc: DEMO_BEHIND_VTRANS task that processes unpacked resources within a per-frame time budget. */
void result_behindVtransTask(void)
{
    unsigned lim = g_9ba7d8;
    int cur;
    short n;
    int cnt;
    int link;
    unsigned char *p;

    for (cur = g_3637e0;; cur = g_3637e0) {
        if (cur >= 0) {
            cnt = g_9baf70[cur].cnt;
            do {
                if (!(!result_isTimeBudgetSpent(lim))) goto out;
                g_9ba7c8++;
            } while (g_9ba7c8 < cnt);
            p = g_9bac60 + cur;
            g_3637e0 = -1;
            *p &= 0xFE;
            g_3637f8++;
            *p |= 0x20;
        }
        g_9ba7c8 = 0;
        n = result_getNextVtransIndex();
        g_3637e0 = n;
        if (n < 0) goto out;
        if (result_allocVtransBuffer(n) == 0) goto out;
        link = (g_9baf70[n].flags >> 12) - 1;
        if (link == n) {
            result_loadVtransTexture(&g_9baf70[n]);
        } else {
            g_3637e0 = -1;
            g_9bac60[n] |= 0x80;
            result_freeHeapPtr(&g_9ba580[n]);
            result_freeHeapPtr(&g_9baf70[n]);
            g_3637f8++;
        }
        if (result_isTimeBudgetSpent(lim)) goto out;
    }
out:
    return;
}
