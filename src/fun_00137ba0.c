#include "symbols.h"

extern void FUN_00323980(int a, int b);

#define BODY(A, B)                       \
    if (*(unsigned char *)p == 0) {                   \
        FUN_00323980(5, 0);              \
        FUN_00323980(6, 0);              \
        FUN_00323980(7, 0);              \
        FUN_00323980(8, 0);              \
        FUN_00323980(9, 0);              \
        FUN_00323890(A, 1, 0);           \
    } else {                             \
        FUN_00323980(34, 0);             \
        FUN_00323980(35, 0);             \
        FUN_00323980(36, 0);             \
        FUN_00323980(37, 0);             \
        FUN_00323980(38, 0);             \
        FUN_00323890(B, 1, 0);           \
    }                                    \
    p[1]++;                              \
    break;

/* FUN_00137ba0 0x137BA0, 1056 bytes */
void FUN_00137ba0(int *arg)
{
    char *p = (char *)arg[4];

    switch (p[1]) {
    case 0x00: BODY(5, 34)
    case 0x01: break;
    case 0x10: BODY(6, 35)
    case 0x11: break;
    case 0x20: BODY(7, 36)
    case 0x21: break;
    case 0x30: BODY(8, 37)
    case 0x31: break;
    case 0x40: BODY(9, 38)
    case 0x41: break;
    }
}
