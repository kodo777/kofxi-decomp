#include "symbols.h"

extern int g_9bd430[];
extern signed char FUN_00198080(unsigned char a, unsigned char b);
extern void FUN_00198140(int a0, int *out, int *a2);
extern int FUN_00199510(int a, int *b, int c);
extern void FUN_00197ff0(void);
extern void pool_freeBlockCoalesce(int p);

/* FUN_0019bf50 0x19BF50, 272 bytes */
int FUN_0019bf50(int a0, unsigned char a1)
{
    if (FUN_00198080(0, 0) == -1) {
        g_9bd4d8 = 0;
        g_9bd4e0 = 0;
        FUN_00198140(a0, g_9bd430, &g_9bd4d8);
    }
    if (FUN_00198080(0, 0) == -6) {
        if (a1 == 0) {
            if (FUN_00199510(g_9bd4d8, &g_9bd4e0, 10000) != 0) {
                FUN_00197ff0();
                if (g_9bd4d8 != 0) {
                    pool_freeBlockCoalesce(g_9bd4d8);
                    g_9bd4d8 = 0;
                }
                return 1;
            }
        } else {
            FUN_00197ff0();
            return 1;
        }
    }
    return 0;
}
