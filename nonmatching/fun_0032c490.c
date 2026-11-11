/* NON-MATCHING best attempt: best 96.0%: only temp-register allocation in the entry-compare loop differs (target loads e[1]->v1, e[0]->v0 reusing e's reg, ours uses a0/v1). flag as unsigned long fixed the lq test. Tried short/int locals for ex/ey, load order */
#include "symbols.h"

extern short *FUN_0018a040(int i);
extern int FUN_0032a850(char *obj, unsigned short v);

/* FUN_0032c490 0x32C490, 384 bytes */
int FUN_0032c490(unsigned short *p, char *obj)
{
    int i = 0;
    int n = 0;
    unsigned short id = p[0];
    unsigned long flag = p[1];
    short y0 = p[2];
    short y1 = p[3];
    short x0 = p[4];
    short x1 = p[5];
    unsigned short mode = p[6];
    short *e;
    do {
        e = FUN_0018a040(i);
        if (e) {
            short ey = e[1];
            int ex = e[0];
            if (ex >= x0 && ex <= x1) {
                if (ey >= y0 && ey <= y1) n++;
            }
        }
        i++;
    } while (i < 4);
    if (flag) {
        if (mode) {
            if (n < 2) FUN_0032a850(obj, id);
        } else if (n > 0) FUN_0032a850(obj, id);
    } else if (mode == 0) {
        if (n >= 2) FUN_0032a850(obj, id);
    } else if (n == 0) FUN_0032a850(obj, id);
    return 7;
}
