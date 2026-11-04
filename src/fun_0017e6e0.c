#include "symbols.h"

extern void FUN_00186e70(char *p);
extern int FUN_00149df0(char *p);
extern void FUN_0016abf0(char *p);
extern void FUN_00185fb0(char *p);

/* FUN_0017e6e0 0x17E6E0, 160 bytes */
void FUN_0017e6e0(char *obj)
{
    char *p = (char *)FUN_00189f20(*(int *)(*(int *)(obj + 16) + 220));
    short r;
    p = *(char **)(p + 16);
    FUN_00186e70(p);
    r = FUN_00149df0(p);
    if (r != -1) {
        *(short *)(p + 240) = r;
        FUN_0016abf0(p);
    }
    if (r == -1) {
        unsigned short t = *(unsigned short *)(p + 242);
        if (t != 0xffff) {
            *(unsigned short *)(p + 240) = t;
            FUN_0016abf0(p);
            *(unsigned short *)(p + 242) = 0xffff;
        }
    }
    FUN_00185fb0(p);
}
