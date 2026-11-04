#include "symbols.h"

extern int FUN_0010cc60(void *);
extern int FUN_0010cb50(void);
extern void FUN_0010caf0(int, int);
extern int FUN_0010ca60(void *);
extern void FUN_0010dda0(int, int);
extern void FUN_0011b310(void *, int);
extern void FUN_001a3c40(void);
extern void FUN_001a3d00(void);
extern char D_9E97C0[];
extern char D_40D6F0[];

/* FUN_001a3d10 0x1A3D10, 160 bytes */
void FUN_001a3d10(void)
{
    int b[12];
    int a[8];
    int h;

    a[1] = 1;
    a[2] = 0;
    a[5] = 0;
    h = FUN_0010cc60(a);
    FUN_0010caf0(FUN_0010cb50(), 2);
    b[3] = 0x2000;
    b[4] = (int)D_40D6F0;
    b[1] = (int)FUN_001a3c40;
    b[2] = (int)D_9E97C0;
    b[5] = 1;
    FUN_0010dda0(FUN_0010ca60(b), h);
    FUN_0011b310(FUN_001a3d00, h);
}
