/* NON-MATCHING best attempt: best 76.2%: bitfield version (a=1; b=7; q=0; h.lo=8; h.m=0; g_9be4b1.hi=1) matches in size; target hoists -0xff1 mask/sll into t0/t1 early and puts sq later; scheduling/regalloc differs. Tried stmt order of sq, union vs separate g_9be4b1, local z for m */
#include "symbols.h"

typedef union {
    __int128 q;
    struct { unsigned short lo : 15; unsigned short hi : 1; } h;
    struct { unsigned char pad0; unsigned char b1 : 7; unsigned char b1h : 1; } b;
} U4b0;
typedef struct { unsigned char lo : 4; unsigned char hi : 4; } N4;
typedef struct { unsigned short lo : 9; unsigned short hi : 7; } H9;
typedef union {
    struct { unsigned char a : 1; unsigned char b : 3; unsigned char c : 4; } b;
    struct { unsigned short x : 4; unsigned short m : 8; unsigned short y : 4; } h;
    struct { unsigned short x : 1; unsigned short z : 3; unsigned short y : 12; } g;
} U530;
extern U4b0 g_9be4b0;
extern N4 g_9be4b7, g_9be4b8;
extern struct { unsigned char lo : 7; unsigned char hi : 1; } g_9be4b1;
extern H9 g_9be4c0, g_9be4d0;
extern U530 g_9be530;
extern void FUN_001009e8(void *, int, int, int, int, int);
extern void FUN_0010cee0(int);
extern void FUN_00100cd8(void *);
extern void FUN_00101150(int, int);

void FUN_001a11f0(int a)
{
    int z = 0;
    FUN_001009e8(&g_9be4c0, 0, 640, 448, 2, 48);
    g_9be530.b.a = 1;
    g_9be530.b.b = 7;
    g_9be4b0.q = 0;
    g_9be4b0.h.lo = 8;
    g_9be530.h.m = (unsigned char)z;
    g_9be4b1.hi = 1;
    g_9be4b7.hi = 1;
    g_9be4b8.lo = 14;
    if (a == 0) {
        g_9be4c0.lo = 140;
    }
    g_9be4d0.lo = 280;
    FUN_0010cee0(0);
    FUN_00100cd8(&g_9be4b0);
    FUN_00101150(0, 0);
}
