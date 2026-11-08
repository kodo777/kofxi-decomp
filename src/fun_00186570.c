#include "symbols.h"

extern void FUN_00186e70(char *p);
extern short FUN_00181ac0(char *p);
extern short FUN_00149df0(char *p);
extern void FUN_0016abf0(char *p);
extern void FUN_00186b00(char *p);
extern void FUN_00185fb0(char *p);

/* FUN_00186570 0x186570, 240 bytes */
void FUN_00186570(char *obj)
{
    char *p;
    unsigned char notDone = 1;
    short r;
    p = *(char **)((char *)FUN_00189f20(*(int *)(*(int *)(obj + 16) + 220)) + 16);
    FUN_00186e70(p);
    r = FUN_00181ac0(p);
    if (r != -1) {
        *(short *)(p + 240) = r;
        FUN_0016abf0(p);
        notDone = 0;
    }
    if (notDone) {
        r = FUN_00149df0(p);
        if (r != -1) {
            *(short *)(p + 240) = r;
            FUN_0016abf0(p);
            notDone = 0;
        }
    }
    if (notDone) {
        unsigned short u = *(unsigned short *)(p + 242);
        if (u != 0xffff) {
            *(short *)(p + 240) = u;
            FUN_0016abf0(p);
            notDone = 0;
        }
    }
    if (notDone) {
        FUN_00186b00(p);
    }
    FUN_00185fb0(p);
}
