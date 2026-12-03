#include "symbols.h"

void side_releaseMemberCharRes(unsigned char *p, int a);

/* practice_releaseUnsharedMemberRes 0x33DF10, 176 bytes */
/* desc: Releases a member's character resources unless the opposing side uses the same character. */
void practice_releaseUnsharedMemberRes(unsigned char a, unsigned char b)
{
    unsigned char *s0;
    unsigned char *s1;
    unsigned char n;
    unsigned char *e;
    unsigned char v;
    int f = a & 1;

    s0 = f ? (unsigned char *)&g_sides[1] : (unsigned char *)&g_sides[0];
    s1 = f ? (unsigned char *)&g_sides[0] : (unsigned char *)&g_sides[1];
    n = f ? 3 : 0;
    e = (unsigned char *)((b << 5) + (int)s0);
    v = e[0x14D];
    if (s1[0x14D] != v && s1[0x16D] != v && s1[0x18D] != v) {
        side_releaseMemberCharRes(e + 0x14C, (unsigned char)n + b);
    }
}
