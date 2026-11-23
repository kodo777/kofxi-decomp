/* NON-MATCHING best attempt: best 76.9%: target computes (g_9eb7e8 + 0x4B400) first with the constant in a real reg (lui v1/ori a2, addu a0,a3,a2) then adds (b-1)*0x20400 with b decremented in a1; ours folds the constant via lui/ori at. Tried: 2D-array view ((char(*)[0x20400])(g+0x4B400))[b-1] 76.9%; int off local + b-- + p=g+off; p+=b*0x20400 gets the add order right but constant still in at (75.4%). Untried: off as volatile/register local, base as struct pointer field, sz declared in inner block */
#include "symbols.h"

extern char g_1c0a390[];
extern char g_1c0a3f0[];
extern char *g_9eb7e8;
extern short g_39a850[][2];
extern short g_39a860[][2];
void FUN_001017f0(void *, void *);
void FUN_00101150(int, int);

/* FUN_0020c440 0x20C440, 272 bytes */
void FUN_0020c440(int a, int b)
{
    char *p;
    int sz;
    int off;
    if (b != 0) {
        sz = 16;
        off = 0x4B400;
        b--;
        p = g_9eb7e8 + off;
        p += b * 0x20400;
        FUN_001014c8(g_1c0a390, g_39a860[a][0], 1, 0, 0, 0, sz, sz);
        FUN_0010cee0(0);
        FUN_001017f0(g_1c0a390, p);
        FUN_00101150(0, 0);
        FUN_001014c8(g_1c0a3f0, g_39a850[a][0], 4, 19, 0, 0, 256, 512);
        FUN_0010cee0(0);
        FUN_001017f0(g_1c0a3f0, p + 0x400);
        FUN_00101150(0, 0);
    }
}
