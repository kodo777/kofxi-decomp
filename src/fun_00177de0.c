#include "symbols.h"

typedef struct {
    short a;
    short b;
    char  c;
} TaskData;


extern char s_3de688[];
extern void FUN_00178170(void);

/* FUN_00177de0 0x177DE0, 80 bytes */
void FUN_00177de0(void)
{
    TaskData *d = task_create(FUN_00178170, s_3de688, 250, 6, 0)->work;
    d->b = 0;
    d->c = 1;
    d->a = 0;
    g_9bace8 = 1;
}
