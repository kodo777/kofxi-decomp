#include "symbols.h"

extern char *FUN_0018dc80(int p, int a, int b, int c);
extern void FUN_00140350(int a, char *o);
extern void FUN_00140740(int a, char *o);
extern void FUN_001408f0(int a, char *o);
extern void FUN_00140c00(int a, char *o);

/* FUN_00140dd0 0x140DD0, 368 bytes */
void FUN_00140dd0(int idx, char *o)
{
    char *t;

    if (*(int *)(o + 0x220) != 0) {
        *(int *)(o + 0x238) = 0;
        *(int *)(o + 0x220) = 0;
    }
    if (*(int *)(o + 0x214) != 0) {
        t = FUN_0018dc80(*(int *)(o + 0xdc), *(unsigned short *)(o + 0xea), *(unsigned char *)(o + 0xf7), 2);
        if (t != 0) {
            unsigned char *p;
            int sum, i, r, id;
            p = (unsigned char *)t + idx * 8;
            r = 256.0f * rand_unitFloat();
            sum = 0;
            i = 0;
            for (; i < 4; i++, p += 2) {
                sum += *p;
                if (sum >= r)
                    break;
            }
            id = *(unsigned short *)p >> 8;
            *(int *)(o + 0x238) = 0;
            if (id < 2) {
                FUN_00140350(id * 5 + 10, o);
            } else if (id < 8) {
                FUN_00140740(id - 2, o);
            } else if (id < 10) {
                FUN_00140740(id + 1, o);
            } else if (id < 20) {
                FUN_001408f0(id - 9, o);
            } else {
                FUN_00140c00(id - 20, o);
            }
            *(unsigned char *)(o + 0x254) = id;
            *(int *)(o + 0x214) = 0;
            *(short *)(o + 0x20c) = 1;
        }
    } else {
        unsigned char c = *(unsigned char *)(o + 0x254);
        if (c >= 20)
            FUN_00140c00(c - 20, o);
    }
}
