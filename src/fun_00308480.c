#include "symbols.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal308480;
#pragma pack()

typedef struct N308480 { struct N308480 *prev; struct N308480 *next; unsigned char *data; int pad; } N308480;
extern N308480 *g_headB; /* 0x1D347BC */
extern N308480 g_poolB[32];/* 0x1D347C0 */

/* stage_parseSection8 0x308480, 160 bytes */
/* desc: Links the eighth stage file section's 44-byte records into a list. */
void stage_parseSection8(unsigned char **arg0)
{
    unsigned char *p = *arg0;
    unsigned int n = 0;
    N308480 *cur;

    if (*p != 0) {
        cur = g_poolB;
        g_headB = cur;
        g_poolB[0].data = p;
        p += 44;
    }
    while (*p != 0) {
        cur->next = &g_poolB[n + 1];
        g_poolB[n + 1].prev = cur;
        n++;
        if (n >= 32) {
            ((Unal308480 *)0)->v = 1;
        }
        cur = cur->next;
        cur->next = 0;
        cur->data = p;
        p += 44;
    }
    *arg0 = p + 4;
}
