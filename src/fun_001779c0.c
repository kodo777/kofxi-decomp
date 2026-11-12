#include "symbols.h"

typedef struct { int a; int cnt; unsigned flags; } Slot;
extern Slot g_9baf70[];
extern unsigned char g_9bac60[];
extern short g_3637e0;
extern unsigned short g_9ba7c8;
extern unsigned g_9ba7d8;
extern char FUN_00177e30(unsigned short);
extern long FUN_00177ba0(void);
extern int FUN_00178040(unsigned int);
extern void FUN_00177cc0(Slot *);
extern void FUN_001769b0(void *);

/* FUN_001779c0 0x1779C0, 480 bytes */
void FUN_001779c0(void)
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
                if (!(!FUN_00178040(lim))) goto out;
                g_9ba7c8++;
            } while (g_9ba7c8 < cnt);
            p = g_9bac60 + cur;
            g_3637e0 = -1;
            *p &= 0xFE;
            g_3637f8++;
            *p |= 0x20;
        }
        g_9ba7c8 = 0;
        n = FUN_00177ba0();
        g_3637e0 = n;
        if (n < 0) goto out;
        if (FUN_00177e30(n) == 0) goto out;
        link = (g_9baf70[n].flags >> 12) - 1;
        if (link == n) {
            FUN_00177cc0(&g_9baf70[n]);
        } else {
            g_3637e0 = -1;
            g_9bac60[n] |= 0x80;
            FUN_001769b0(&g_9ba580[n]);
            FUN_001769b0(&g_9baf70[n]);
            g_3637f8++;
        }
        if (FUN_00178040(lim)) goto out;
    }
out:
    return;
}
