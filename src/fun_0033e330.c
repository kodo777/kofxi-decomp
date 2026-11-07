#include "symbols.h"

extern char s_404f08[];

typedef struct { int pad[4]; int *data; } TaskRec;
extern TaskRec *task_create(void (*fn)(void), char *name, int a, int b, int c);

/* FUN_0033e330 0x33E330, 208 bytes */
void FUN_0033e330(void (*fn)(void), signed char a1, unsigned char a2, short a3, short t0,
                  int t1, int t2, int t3, int s9, int s10)
{
    char *p = (char *)task_create(fn, s_404f08, 0, 0x34, 0)->data;
    *(int *)(p + 12) = a1;
    *(unsigned char *)(p + 0) = a2;
    *(short *)(p + 2) = a3;
    *(short *)(p + 4) = t0;
    *(unsigned char *)(p + 1) = 0;
    *(int *)(p + 0x14) = 0x30;
    *(int *)(p + 0x18) = t1;
    *(volatile int *)(p + 0x20) = t2;
    *(volatile int *)(p + 0x20) = t3;
    *(volatile int *)(p + 0x20) = s9;
    *(int *)(p + 0x2c) = s10;
}
