/* NON-MATCHING best attempt: best 96.3%: only diff is delay-slot fill at first jal FUN_00311ae0 (target sw g_1d4d948=0 in slot, ours addu s0 in slot). Tried g=0 before/after p, before/after call; int c with c&0xffff, else-if chain; retry2 (opus): base local + uchar ua/ub copies (no change), volatile-cast store after p (no change), volatile store before p (worse, register swap v0/v1). Candidate for permuter */
#include "symbols.h"

void FUN_00311ae0(int, int, int *);
void FUN_00311e90(void);
void FUN_00311eb0(void);
void FUN_00311c00(int, int, int, int, int);

/* FUN_00311f50 0x311F50, 432 bytes */
void FUN_00311f50(int a, int b)
{
    int x = 12;
    int y = 16;
    unsigned short *p;
    int c;

    FUN_0010cee0(0);
    p = (unsigned short *)((char *)g_1d50990 + g_1d50990[(b & 0xff) + (a & 0xff) * g_1d4d920]);
    g_1d4d948 = 0;
    FUN_00311ae0(a & 0xff, b & 0xff, g_1d50990);
    FUN_00311e90();
    while ((c = *p) != 0xffff) {
        if (c == 0xfffe) {
            x = 12;
            y += 24;
        } else if (c == 0xfffd) {
            x += 24;
        } else {
            int v = c & 0xffff;
            FUN_00311c00(x, y, (unsigned short)(v / 100),
                         (unsigned short)((v % 10) * 24),
                         (unsigned short)((v % 100 / 10) * 24));
            g_1d4d948++;
            if (g_1d4d948 == 64) {
                FUN_00311eb0();
                g_1d4d948 = 0;
            }
            x += 24;
        }
        p++;
    }
    FUN_00311eb0();
}
