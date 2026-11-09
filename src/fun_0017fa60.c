#include "symbols.h"

extern void FUN_00186e70(char *p);
extern int FUN_0018aef0(char *p);
extern void FUN_0016abf0(char *p);
extern void FUN_0017f860(char *p, int a);
extern void FUN_00185fb0(char *p);

/* FUN_0017fa60 0x17FA60, 320 bytes */
void FUN_0017fa60(char *obj)
{
    char *p = (char *)FUN_00189f20(*(int *)(*(int *)(obj + 16) + 220))[4];
    short r;
    if (p[1406] > 0) {
        p[1406]--;
        if (p[1406] == 0) {
            *(int *)(p + 624) |= 0x600;
            p[1406] = -1;
            *(unsigned short *)(p + 1332) |= 0x400;
        }
    }
    FUN_00186e70(p);
    p[1405]--;
    if (p[1405] == 0) {
        if (*(unsigned short *)(p + 1332) & 0x40) {
            *(unsigned short *)(p + 1332) &= 0xffbf;
            *(unsigned short *)(p + 1332) |= 0x2000;
            FUN_0017f860(p, *(unsigned short *)(p + 1332));
        }
        if (*(int *)(p + 1172) & 1) {
            *(int *)(p + 1328) |= 0x80000000;
        }
        if (*(int *)(p + 1172) & 0x200) {
            *(char *)(p + 246) = 2;
        } else {
            *(char *)(p + 246) = *(unsigned char *)(p + 1407);
        }
    }
    r = FUN_0018aef0(p);
    if (r != -1) {
        *(short *)(p + 240) = r;
        FUN_0016abf0(p);
    }
    FUN_00185fb0(p);
}
