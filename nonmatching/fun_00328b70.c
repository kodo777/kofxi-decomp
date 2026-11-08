/* NON-MATCHING best attempt: best 94.4%: only the scheduling of the 4 global loads for FUN_0015eaa0 args differs (target order 9b4154,9b4172,9b4171,9b4175; ours 4172,4175,4171,4154); tried temps, if/else join var g=q->g, int a & 0xFFFF */
#include "symbols.h"

typedef struct { char pad[0x10]; short *data; } TaskRec;
extern TaskRec *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void FUN_0019adf0(void);
extern int FUN_0015eaa0(int a, int b, int c, int d);
extern float FUN_003234f0(unsigned short a, unsigned short b);
extern void FUN_0019c4d0(float f);
extern char s_4043b0[];
extern int g_9b4154;
extern unsigned char g_9b4171, g_9b4172, g_9b4175;

typedef struct { char pad[0xD4]; unsigned short f; char pad2[4]; unsigned short g; char pad3[2]; unsigned short i; } Arg;

/* FUN_00328b70 0x328B70, 224 bytes */
int FUN_00328b70(unsigned short *p, Arg *q)
{
    int a = p[0];
    short b = ((short *)p)[1];
    short c = ((short *)p)[2];
    short *d;
    unsigned short g;
    q->f &= 0xFE7F;
    d = task_create(FUN_0019adf0, s_4043b0, 59, 1596, 0)->data;
    d[0] = b;
    d[1] = c;
    if ((a & 0xFFFF) != 0) {
        g = q->g;
    } else {
        int x0 = g_9b4154;
        int x1 = g_9b4172;
        int x3 = g_9b4171;
        int x2 = g_9b4175;
        d[0x13] = FUN_0015eaa0(x0, x1, x2, x3);
        g = q->g;
    }
    FUN_0019c4d0(FUN_003234f0(g, q->i));
    return 3;
}
