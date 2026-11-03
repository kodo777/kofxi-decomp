#include "symbols.h"

extern char *FUN_00189fe0(int a);
extern void FUN_00186e70(char *p);
extern int FUN_0018b3a0(char *p);
extern void FUN_0016abf0(char *p);
extern void FUN_00186b00();
extern void FUN_00185fb0(char *p);

/* FUN_00186a90 0x186A90, 112 bytes */
void FUN_00186a90(char *obj)
{
    char *p = FUN_00189fe0(*(int *)(*(int *)(obj + 16) + 220));
    short r;
    FUN_00186e70(p);
    r = FUN_0018b3a0(p);
    if (r != -1) {
        *(short *)(p + 240) = r;
        FUN_0016abf0(p);
    }
    FUN_00186b00(p);
    FUN_00185fb0(p);
}
