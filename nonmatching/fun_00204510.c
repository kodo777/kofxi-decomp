/* NON-MATCHING best attempt: best 77.5%: register allocation differs (s-reg assignment of tbl/string/loop vars, s_399c80 base hoisting), call-arg temps in delay slots, 8 bytes over. Tried int vs uchar loop vars, int tbl, unsigned &0x1F, temps for call args */
#include "symbols.h"
#include "menuctx.h"

extern void FUN_00204480(int a0, int a1, char *a2);
extern int g_399820[];
extern int g_399860[];
extern char s_399c80[];
extern char s_39a10c[], s_39a118[], s_39a124[], s_39a130[];

#define B(o) (*((unsigned char *)g_menuCtx + (o)))
#define W(o) (*(int *)((unsigned char *)g_menuCtx + (o)))

/* FUN_00204510 0x204510, 896 bytes */
void FUN_00204510(void)
{
    int *tbl;
    unsigned char k;
    int r, c;
    unsigned char n;
    int x, y;
    unsigned char sel;
    int *p;
    char *s;

    if (B(0x4F0) != 3)
        k = 54;
    else
        k = 53;
    if (W(0x1C) != 0)
        n = 12;
    else
        n = B(0x502);

    if (B(0x4FF) == 0 || W(0x18) != 0) {
        if (W(0x8) != 0 && B(0x4F9) == W(0x5C)) {
            if (B(0x4FF) != 0) {
                if (B(0x4FA) != B(0x65))
                    return;
                x = 62;
                tbl = g_399860;
            } else {
                if (B(0x4FA) != W(0x20))
                    return;
                x = 336;
                tbl = g_399820;
            }
            s = s_399c80 + k * 12;
            for (r = B(0x4FC); r < B(0x4FE) + 1; r++) {
                p = tbl + r;
                for (c = B(0x4FB); c < B(0x4FD) + 1; c++) {
                    FUN_00204480(x + c * 16, *p, s);
                }
            }
            if (B(0x4F0) == 3 && ((unsigned)g_9bda70 & 0x1F) < 16) {
                y = 16.0f * ((unsigned int)B(0x4FB) + (B(0x4FD) - B(0x4FB)) / 2.0f) + x;
                {
                    int t = tbl[B(0x4FC)] - 16;
                    if (B(0x4FC) > 0)
                        FUN_00204480(y, t, s_39a10c);
                }
                {
                    int t = tbl[B(0x4FE)] + 16;
                    if (B(0x4FE) < n - 1)
                        FUN_00204480(y, t, s_39a118);
                }
                y = tbl[B(0x4FC)] + (tbl[B(0x4FE)] - tbl[B(0x4FC)]) / 2.0f;
                {
                    int t = x + (B(0x4FB) * 16 - 16);
                    if (B(0x4FB) > 0)
                        FUN_00204480(t, y, s_39a124);
                }
                {
                    int t = x + B(0x4FD) * 16 + 16;
                    if (B(0x4FD) < 14)
                        FUN_00204480(t, y, s_39a130);
                }
            }
        }
    }
}
