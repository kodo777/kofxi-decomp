/* NON-MATCHING best attempt: best 99.9%: only addu v0,s2,s5 operand order at e=a+off (ours s5,s2). Fixed: struct E10[10-byte] array index for 0x318 load, if (t==0||t>16) return 0 (b;nop), 2-arg g_365ce0[k](a,b) (k in a2). Tried for e: (uchar*)a+off, ((E10*)a+d) (s5,s2), struct reads twice (CSE'd 0x318, 93.8%). Next: &((E10*)a)[d] index form, off+a, e as struct E10* with field offsets */
#include "symbols.h"

extern int g_9bd170;
extern int g_9bd0f0;
extern int (*g_365ce0[])(char *, char *);
extern int FUN_0018a040(void);
extern char *FUN_0018d800(unsigned short a, unsigned char b);

struct E10 { unsigned char v0, v1, v2, pad[7]; };

/* FUN_001941f0 0x1941F0, 752 bytes */
int FUN_001941f0(char *a, char *b, unsigned char *c, unsigned char d)
{
    unsigned char s0, s1;
    unsigned char u, k, a3, a2;
    int t;
    int i, v;
    int off;
    unsigned char *e;

    off = d * 10;
    u = ((struct E10 *)(a + 0x318))[d].v0;
    if (!(*(unsigned int *)(b + 0xDC) & 0x300)) return 0;
    t = (unsigned char)u;
    if (t == 0 || t > 16) return 0;
    {
      {
        s1 = t - 1;
        if (s1 >= 16) {
          return 0;
        } else {
            v = (unsigned char)FUN_0018d800(*(unsigned short *)(a + 0xEA), 3)[s1] - 1;
            s0 = v % 4;
            k = v / 4;
            if (c[0] != 0 && s0 < c[1]) return 0;
            if (k != 5) {
                for (i = 3; i >= 0; i--) {
                    if ((((unsigned char *)b)[0x283] & (1 << i)) && s0 == i) return 0;
                }
            }
            if (g_365ce0[k](a, b) == 0) return 0;
            if (g_gameMode == 7 && g_sides[g_9e9720].b07 == 0) {
                int p = FUN_0018a040();
                if (p == (int)a && (*(unsigned int *)(p + 0x49C) & 0x80)) return 0;
            }
            c[0] = 1;
            c[1] = s0;
            c[0x24] = (*(unsigned int *)(b + 0xDC) & 0xC) >> 2;
            c[0x25] = (*(unsigned int *)(b + 0xDC) & 0x30) >> 4;
            c[0x26] = (*(unsigned int *)(a + 0xDC) & 0xC) >> 2;
            c[0x27] = (*(unsigned int *)(a + 0xDC) & 0x30) >> 4;
            e = (unsigned char *)((struct E10 *)a + d);
            a2 = e[0x31A];
            a3 = e[0x319];
            if (((unsigned char *)a)[0x8C] & 2) a3 |= 0x40; else a3 &= 0xBF;
            c[0x14] = 2;
            c[0x16] = a3;
            c[0x15] = s1;
            c[0x17] = a2;
            *(int *)(c + 0x18) = g_9bd170;
            *(int *)(c + 0x1C) = (int)a;
            c[0x20] = s1;
            c[0x21] = a3;
            c[4] = 2;
            c[6] = a3;
            c[5] = s1;
            c[7] = a2;
            *(int *)(c + 8) = g_9bd0f0;
            *(int *)(c + 0xC) = (int)b;
            c[0x10] = s1;
            c[0x11] = a3;
            return 1;
        }
        return 0;
      }
      return 0;
    }
    return 0;
}
