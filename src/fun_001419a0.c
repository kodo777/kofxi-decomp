#include "symbols.h"

extern void FUN_0018b4f0(char *);
extern void FUN_00163e80(char *);
extern void FUN_001649d0(char *);
extern int FUN_00149df0(char *);
extern void FUN_0016b220(char *);

/* FUN_001419a0 0x1419A0, 208 bytes */
void FUN_001419a0(char *arg0)
{
    char *p = *(char **)(arg0 + 0x10);
    short r;
    unsigned short u;

    *(unsigned int *)(p + 0x494) &= 0xFDFFFFFF;
    *(unsigned int *)(p + 0x498) &= ~0x20;
    *(unsigned int *)(p + 0x498) &= ~0x80;
    FUN_0018b4f0(p);
    FUN_00163e80(p);
    if (*(unsigned short *)(p + 0x5E0) & 0x8000) {
        FUN_001649d0(arg0);
        return;
    }
    r = FUN_00149df0(p);
    if (r != -1) {
        *(unsigned short *)(p + 0xF0) = r;
        FUN_0016b220(p);
    }
    u = *(unsigned short *)(p + 0xF2);
    if (u != 0xffff) {
        *(unsigned short *)(p + 0xF0) = u;
        FUN_0016b220(p);
    }
}
