#include "symbols.h"
extern int FUN_00142040(char *a);

extern int *FUN_00142270(char *a);
extern void callQueueB_flush(char *a);
extern void callQueueA_flush(char *a);
extern void FUN_0015ef80(char *a, int b);
extern void FUN_001614a0(char *a, char *b, int c);
extern void FUN_00161a40(char *a);
extern void FUN_00173920(char *a);
extern void FUN_00186e10(char *a);
extern void FUN_00193de0(char *a);
extern void FUN_001897f0(char *a);
extern void FUN_00189a50(char *a);

/* FUN_00144c70 0x144c70, 416 bytes */
int FUN_00144c70(void *unused, char *p, int b)
{
    if (*(int *)(p + 0xdc) & 0x1402800) {
        if (*(int *)((char *)FUN_00142270(p) + 0x494) & 0x8000000) {
            *(int *)(p + 0x270) |= 0x18000;
        } else {
            *(int *)(p + 0x270) &= 0xfffe7fff;
        }
    }
    FUN_0015ef80(p, b);
    {
        short dy = *(short *)(p + 2) - *(short *)(p + 0x436);
        *(short *)(p + 0x430) += (short)(*(short *)p - *(short *)(p + 0x434));
        *(short *)(p + 0x432) += dy;
    }
    FUN_001614a0(p, p + 0x268, *(unsigned char *)(p + 0x8c));
    FUN_00161a40(p + 0x5f8);
    if (*(int *)(p + 0xdc) & 0x1e03c00) {
        *(short *)(p + 0x43a) = FUN_00142040(p);
    } else {
        *(short *)(p + 0x43a) = 0;
    }
    *(unsigned short *)(p + 0x42e) &= 0xfff;
    if (*(unsigned short *)(p + 0x43a) & ~*(unsigned short *)(p + 0x42e) & 0xffff) {
        return *(unsigned short *)(p + 0xf2) != 0xffff ? 0 : 0x20;
    }
    FUN_00142040(p);
    callQueueB_flush(p);
    callQueueA_flush(p);
    FUN_00173920(p);
    FUN_00186e10(p);
    FUN_00193de0(p);
    FUN_001897f0(p);
    FUN_00189a50(p);
    return 0;
}
