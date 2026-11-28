#pragma readonly_strings on   /* string literals in .rodata, as in the original build (docs/FILE-SPLITS.md) */
#include "symbols.h"
extern void FUN_001b8198(void *p);
extern void FUN_001b8298(void *p);
extern void *FUN_001265f8(int n);
extern void FUN_001b3670(int a);
extern void FUN_00102000(void *f);
extern void FUN_001b48c8(int a, int b);
extern void FUN_001b1d28(void);
extern void FUN_001a1520(void);
typedef struct {
    void *vt;
    int a;
    int b[3];
} ObjA;
typedef struct {
    void *vt;
    int cnt;
    void *buf;
    int size;
} ObjB;
typedef struct { unsigned short x : 9; unsigned short y : 7; } Bf9;
extern Bf9 g_9be6c8, g_9be6f0, g_9be700, g_9be7f0;
extern char g_9be690[];
extern long long g_9be790, g_9be880;
extern int g_9be470, g_9be490, g_9be498, g_frameB, g_9bda28, g_9bda70, g_9be688;
extern char s_3df380[], s_3df3b8[], s_3df3c8[], s_3df3d8[], s_3df3e0[], s_3df3e8[], s_3df3f0[];
extern void FUN_001284a8();
extern int FUN_00129e28();
extern void FUN_001a0f90(void);
extern void FUN_0011ca10(int *);
extern void FUN_00128ee0(int);
extern void FUN_001a5908(int);
extern void FUN_001a1d10(void);
extern void FUN_001a36f0(void);
extern int FUN_001024e0(int);
extern void FUN_00100230(int, int, int, int);
extern void FUN_00100dc0(void *, int, int, int, int, int, int);
extern void FUN_001a4b00(void);
extern void FUN_001a77f0(void);
extern void FUN_001a1f40(void);
extern void FUN_0014c2e0(void);
extern int FUN_001010b8(int);
extern void FUN_001a1380(void);
extern int FUN_001a2d00(void);
extern void FUN_0010cee0(int);
extern void FUN_00101150(int, int);
extern void FUN_001a7b70(void);
extern void FUN_0031f1f0(void);
extern void FUN_003431f0(void);
extern void FUN_00203c50(void);
extern void FUN_002fd060(void);
extern void FUN_00311a40(void);
extern void FUN_0032c790(void);
extern void FUN_001a21d0(void);
extern void FUN_00343980(void);
extern int FUN_001a1ab0(void);
extern void FUN_0031f390(void);
extern void FUN_001a1d50(void);
extern int FUN_00101058(void *, int);
extern void FUN_0031e820(void);
extern void FUN_001a11f0(short);
extern void FUN_0030d500(void);
extern void FUN_001a10a0(short);
extern void FUN_0031e590(void);
extern void FUN_0031eeb0(void);
extern void FUN_0020ebb0(void);
extern void FUN_00303440(void);
extern void FUN_00300780(void);
extern void FUN_003122b0(void);
extern void FUN_001a7d60(int);
void FUN_001a1550(void);
void FUN_001a1600(int argc, char **argv);

/* FUN_001a1550 0x1A1550, 176 bytes */
void FUN_001a1550(void)
{
    ObjA a;
    ObjB b;

    FUN_001272d8(&a, 0, 20);
    a.a = 0;
    a.vt = "data";
    FUN_001b8198(&a);
    FUN_001272d8(&b, 0, 16);
    b.cnt = 32;
    b.vt = "zdx\\0flistht.dir";
    b.size = (b.cnt + 1) * 2 + 16;
    b.buf = FUN_001265f8(b.size);
    FUN_001b8298(&b);
    FUN_001b3670(0);
    FUN_00102000(FUN_001a1520);
    FUN_001b48c8(2, 14);
    FUN_001b1d28();
}
/* FUN_001a1600 0x1A1600, 1200 bytes */
void FUN_001a1600(int argc, char **argv)
{
    int sp[2];
    int i;

    FUN_001284a8(s_3df3b8);
    FUN_001a0f90();
    FUN_0011ca10(sp);
    FUN_00128ee0(sp[0] / 256);
    FUN_001a5908(2);
    *(volatile int *)0x10000010 = 0x83;
    *(volatile int *)0x10000000 = 0;
    FUN_001284a8(s_3df3c8);
    for (i = 0; i < argc; i++)
        FUN_001284a8(s_3df3d8, i, *(int *)(argv + i));
    g_9be470 = 0;
    if (argc > 1) {
        if (FUN_00129e28(argv[1], s_3df3e0) == 0)
            g_9be470 = 1;
        if (FUN_00129e28(argv[1], s_3df3e8) == 0)
            g_9be470 = 2;
    }
    FUN_001a1d10();
    FUN_001a36f0();
    g_9be688 = FUN_001024e0(2);
    FUN_00100230(0, 1, 2, 0);
    FUN_00100dc0(g_9be690, 0, 640, 448, 1, 48, 1);
    g_9be6c8.x = 0x8C;
    g_9be6f0.x = 0x8C;
    g_9be700.x = 0x118;
    g_9be7f0.x = 0x118;
    g_9be790 = 0x3f80000080000000LL;
    g_9be880 = 0x3f80000080000000LL;
    FUN_001a4b00();
    FUN_001a77f0();
    FUN_001a1f40();
    g_frameB = 0;
    FUN_001a1550();
    FUN_0014c2e0();
    while (FUN_001010b8(0) == 0)
        ;
    if (g_9be470 != 0) {
        if (FUN_00129e28(argv[2], s_3df3f0) == 0)
            FUN_001a1380();
    } else if (FUN_001a2d00() != 0) {
        do {
            FUN_001010b8(0);
            FUN_0010cee0(0);
            FUN_00101150(0, 0);
        } while (FUN_001a2d00() != 0);
    }
    FUN_001a7b70();
    FUN_0031f1f0();
    g_9bda28 = FUN_0019f600();
    g_frameB = 0;
    FUN_003431f0();
    FUN_00203c50();
    FUN_002fd060();
    FUN_00311a40();
    FUN_0032c790();
    while (FUN_001010b8(0) == 0)
        ;
    for (;;) {
        do {
            FUN_001a21d0();
            FUN_00343980();
        } while (FUN_001a1ab0() != 0);
        g_9bda70 += 1;
        g_9bda28 = FUN_0019f600();
        FUN_0031f390();
        if (g_9be498 != 0) {
            do {
                FUN_001010b8(0);
                FUN_001a21d0();
            } while (--g_9be498 != 0);
        }
        FUN_001010b8(0);
        FUN_001a1d50();
        FUN_0010cee0(0);
        FUN_0010cee0(0);
        FUN_00101150(0, 0);
        if (FUN_00101058(g_9be690, g_frameB) != 0)
            FUN_001284a8(s_3df380);
        FUN_00101150(0, 0);
        FUN_0031e820();
        FUN_001a11f0(g_frameB & 1);
        FUN_0030d500();
        FUN_001a10a0(g_frameB & 1);
        FUN_0031e590();
        FUN_0031eeb0();
        FUN_0020ebb0();
        FUN_00303440();
        FUN_00300780();
        FUN_003122b0();
        FUN_001a7d60(g_frameB & 1);
        g_frameB += 1;
        g_9be490 ^= 1;
        *(volatile int *)0x10000000;
    }
}
