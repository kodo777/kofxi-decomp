/* NON-MATCHING best attempt: best 65.9%: compiler sinks offset calc ((p[0]<<6)/2 + base) after first call keeping p[0] in s0; target computes base+offset into s0 before the calls. Tried s temp, x local, int off, calc order vs p+=4; all same output */
#include "symbols.h"

extern char g_1dde760[];
extern char g_1dcf3c0[];
extern void FUN_001017f0(char *, char *);
extern void FUN_00101150(int, int);

/* FUN_0032dee0 0x32DEE0, 528 bytes */
void FUN_0032dee0(unsigned short a, unsigned short b, unsigned short *p, char *base)
{
    if (p != g_1da4790) {
        if (p[0] != 0 && p[1] == 0) {
            char *s;
            int off = ((int)p[0] << 6) / 2;
            s = base + off;
            p += 4;
            FUN_001014c8(g_1dde760, 0x3480, 8, 20, 0, 0, (short)(a * 8), (short)(b * 8));
            FUN_0010cee0(0);
            FUN_001017f0(g_1dde760, s);
            FUN_00101150(0, 0);
        } else {
            FUN_001014c8(g_1dde760, 0x3480, 8, 20, 0, 0, (short)(a * 8 + 8), (short)(b * 8 + 8));
            FUN_0010cee0(0);
            FUN_001017f0(g_1dde760, g_1dcf3c0);
            FUN_00101150(0, 0);
            while (p[0] != 0) {
                char *s;
                unsigned short c = p[1], d = p[2], e = p[3];
                s = base + (((int)p[0] << 6) / 2);
                p += 4;
                FUN_001014c8(g_1dde760, 0x3480, 8, 20, (short)(d * 8), (short)(e * 8), 8, (short)(c * 8));
                FUN_0010cee0(0);
                FUN_001017f0(g_1dde760, s);
                FUN_00101150(0, 0);
            }
        }
        g_1da4790 = p;
    }
}
