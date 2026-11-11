#include "symbols.h"

extern int *FUN_0018a010(int p);
extern void FUN_0013c670(int *a);
extern void FUN_0013c6f0(int *a);
extern void FUN_0013c750(int *a);
extern void FUN_0013c870(int *a);
extern void FUN_0013cfa0(int *a);
extern int g_415c70;

/* FUN_0013bcf0 0x13BCF0, 400 bytes */
int FUN_0013bcf0(int *a)
{
    int *p = FUN_0018a010(a[55]);
    if (p == 0) {
        return 1;
    }
    if (p[294] & 0x4000) {
        if (!(a[143] & 2)) {
            if (a[293] & 1) {
                a[143] |= 2;
                FUN_0013c6f0(a);
            }
        }
        a[130] = 0;
        return 1;
    }
    a[143] &= ~2;
    if (a[294] & 0x2000) {
        if (!(a[143] & 1)) {
            if (a[7] < 0) {
                a[143] |= 1;
                FUN_0013c750(a);
            }
        }
        a[130] = 0;
        return 1;
    }
    a[143] &= ~1;
    if (a[293] & 0x80) {
        FUN_0013c670(a);
        return 1;
    }
    if (g_415c70) {
        if ((a[293] & 1) || (a[293] & 0x400)) {
            if (!(a[143] & 0x4000)) {
                a[143] |= 0x4000;
                FUN_0013c870(a);
            }
            if (a[143] & 0x8000) {
                FUN_0013cfa0(a);
                return 1;
            }
        } else {
            a[143] &= ~0x4000;
            a[143] &= ~0x8000;
        }
    }
    return 0;
}
