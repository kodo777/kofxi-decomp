#include "symbols.h"

extern ListNode g_1d34cc0[]; /* 0x1D34CC0 */
extern char g_1d339a0[]; /* 0x1D339A0 */

/* stage_parseSection6 0x308270, 304 bytes */
/* desc: Parses the sixth stage data section, linking its 0x10010-byte blocks into a list; sits between the section 5 and section 7
 * parsers. */
void stage_parseSection6(unsigned char **arg0)
{
    unsigned char *p = *arg0;
    unsigned int n = 0;
    ListNode *cur;

    FUN_001272d8(g_1d339a0, 0, 0x80);
    while ((unsigned int)p & 0xF) {
        p++;
    }
    if (*p != 0) {
        cur = g_1d34cc0;
        g_1d347b4 = (N308a20 *)cur;
        g_1d34cc0[0].data = p;
        g_1d34cc0[0].pad[1] = 0;
        p += 0x10010;
    }
    while (*p != 0) {
        cur->next = &g_1d34cc0[n + 1];
        g_1d34cc0[n + 1].prev = cur;
        if (++n >= 32) {
            *(int *)1 = 1;
        }
        cur = cur->next;
        cur->next = 0;
        cur->data = p;
        cur->pad[1] = n;
        p += 0x10010;
    }
    *arg0 = p + 4;
}
