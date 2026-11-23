/* NON-MATCHING best attempt: best 65.9%: CW copy-propagates s=base+((p[0]<<6)/2) to its use after the calls (p[0] kept in s0); target computes s into s0 before the calls. Also tried (all byte-identical output, 65.9%): static inline draw(x,y,w,h,img) helper for the 4-call sequence, static inline img(base,ushort) returning the pointer, comma expression f((g(),h(),buf), s). Untried: base as a struct/array pointer type, volatile/stack s, different p element type */
#include "symbols.h"

extern char g_1dde760[];
extern char g_1dcf3c0[];
extern void FUN_001017f0(char *, char *);
extern void FUN_00101150(int, int);

static inline void draw(short x, short y, short w, short h, char *img)
{
    FUN_001017f0((FUN_001014c8(g_1dde760, 0x3480, 8, 20, x, y, w, h), FUN_0010cee0(0), g_1dde760), img);
    FUN_00101150(0, 0);
}

static inline char *img(char *base, unsigned short i)
{
    return base + ((int)i << 6) / 2;
}

/* FUN_0032dee0 0x32DEE0, 528 bytes */
void FUN_0032dee0(unsigned short a, unsigned short b, unsigned short *p, char *base)
{
    if (p != g_1da4790) {
        if (p[0] != 0 && p[1] == 0) {
            char *s = img(base, p[0]);
            p += 4;
            draw(0, 0, a * 8, b * 8, s);
        } else {
            draw(0, 0, a * 8 + 8, b * 8 + 8, g_1dcf3c0);
            while (p[0] != 0) {
                unsigned short c = p[1], d = p[2], e = p[3];
                char *s = img(base, p[0]);
                p += 4;
                draw(d * 8, e * 8, 8, c * 8, s);
            }
        }
        g_1da4790 = p;
    }
}
