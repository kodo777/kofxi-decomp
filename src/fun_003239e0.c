#include "symbols.h"

typedef struct {
    char  pad[16];
    char *data;
} TaskX;

extern char s_403ef0[];
extern void FUN_00327f10(void);
extern TaskX *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern float FUN_003234f0(int a, int b);
extern void FUN_00323ad0(int a, int b, void *p, int c);
extern void FUN_003235f0(int a, int b, void *t, int c);

/* FUN_003239e0 0x3239E0, 240 bytes */
void FUN_003239e0(int a0, int a1, int a2, int a3, int a4, int a5)
{
    TaskX *t = task_create(FUN_00327f10, s_403ef0, 64, 316, 0);
    if (t != 0) {
        char *d = t->data;
        *(float *)(d + 16) = FUN_003234f0(a0, a2);
        FUN_00323ad0(a0, a1, d + 200, a5);
        *(short *)(d + 224) = a3;
        *(short *)(d + 226) = a4;
        *(short *)(d + 222) = a2;
        *(short *)(d + 220) = a5;
        FUN_003235f0(a0, a2, t, a5);
    }
}
