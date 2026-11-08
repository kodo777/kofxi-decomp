#include "symbols.h"

extern signed char FUN_00198080(unsigned char a, unsigned char b);
extern void FUN_00198140(int a0, int *out, int *a2);
extern void FUN_00197ff0(void);
extern int g_9bd430[32];

int FUN_0018f4b0(int *p, int n)
{
    int i;
    int *b;
    int *a;
    signed char r;
    if (FUN_00198080(0, n - 1) == -1) {
        i = 0;
        if (n > 0) {
        b = g_9bbb70;
        a = g_9bd430;
        do {
            FUN_00198140(*p, a, b);
            p++;
            b++;
            a++;
            i++;
        } while (i < n);
        }
    }
    r = FUN_00198080(0, n - 1);
    if (r == -1 || r == -6) {
        slots32_release();
        FUN_00197ff0();
        return 1;
    }
    return 0;
}
