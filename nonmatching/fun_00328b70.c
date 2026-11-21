/* NON-MATCHING best attempt: best 99.4%: real proto short FUN_0015eaa0(uint,uchar,uchar,int) + if/else join g=q->g + direct args with extern volatile on g_9b4154 and g_9b4172 fixed order of first two loads (94.4->99.4); left: last pair, target lui 4175,lui 4171,lbu 4171(a3),lbu 4175(a2 in delay slot), ours lui/lbu 4171 and 4175 swapped; volatile 4171 too: no change. Untried: volatile 4175 only/others subsets, temps for last two */
#include "symbols.h"

typedef struct { char pad[0x10]; short *data; } TaskRec;
extern TaskRec *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void FUN_0019adf0(void);
extern short FUN_0015eaa0(unsigned int side, unsigned char key, unsigned char dir, int flag);
extern float FUN_003234f0(unsigned short a, unsigned short b);
extern void FUN_0019c4d0(float f);
extern char s_4043b0[];
extern volatile unsigned int g_9b4154;
extern volatile unsigned char g_9b4172, g_9b4171;
extern unsigned char g_9b4175;

typedef struct { char pad[0xD4]; unsigned short f; char pad2[4]; unsigned short g; char pad3[2]; unsigned short i; } Arg;

/* FUN_00328b70 0x328B70, 224 bytes */
int FUN_00328b70(unsigned short *p, Arg *q)
{
    unsigned short a = p[0];
    short b = ((short *)p)[1];
    short c = ((short *)p)[2];
    short *d;
    unsigned short g;
    q->f &= 0xFE7F;
    d = task_create(FUN_0019adf0, s_4043b0, 59, 1596, 0)->data;
    d[0] = b;
    d[1] = c;
    if (a != 0) {
        g = q->g;
    } else {
        d[0x13] = FUN_0015eaa0(g_9b4154, g_9b4172, g_9b4175, g_9b4171);
        g = q->g;
    }
    FUN_0019c4d0(FUN_003234f0(g, q->i));
    return 3;
}
