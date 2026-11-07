#include "symbols.h"

extern char *FUN_00189fe0(int a);
extern void FUN_00186e70(char *p);
extern int FUN_001601a0(char *p);
extern int FUN_0018b320(char *p);
extern void FUN_0016abf0(char *p);
extern void FUN_00185fb0(char *p);

/* FUN_001869b0 0x1869B0, 224 bytes */
void FUN_001869b0(char *obj)
{
    char *p = FUN_00189fe0(*(int *)(*(int *)(obj + 16) + 220));
    short r;
    FUN_00186e70(p);
    if (*(unsigned short *)(p + 236) == 0x49) {
        if (FUN_001601a0(p + 616)) {
            *(char *)(p + 246) = 2;
        }
    } else if (*(unsigned short *)(p + 236) == 0) {
        *(char *)(p + 246) = 2;
    } else if (*(unsigned short *)(p + 236) == 5) {
        *(char *)(p + 246) = 2;
    } else if (*(int *)(p + 1172) & 0x200) {
        *(char *)(p + 246) = 2;
    }
    r = FUN_0018b320(p);
    if (r != -1) {
        *(short *)(p + 240) = r;
        FUN_0016abf0(p);
    }
    FUN_00185fb0(p);
}
