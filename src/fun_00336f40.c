#include "symbols.h"

typedef struct {
    char  a;
    char  b;
    short c;
    short d;
    char  pad6[6];
    int   e;
    char  pad10[4];
    int   g;
    int   h;
    int   i;
    char  pad20[12];
    int   j;
} TaskData;

typedef struct {
    char      pad[16];
    TaskData *data;
} Task;

extern char s_404b90[];
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);

/* FUN_00336f40 0x336F40, 160 bytes */
void FUN_00336f40(void (*fn)(void), char v, char a, short b, short c, int d)
{
    TaskData *t = task_create(fn, s_404b90, 0, 52, 0)->data;
    t->e = v;
    t->i = v;
    t->a = a;
    t->c = b;
    t->d = c;
    t->b = 0;
    t->g = 48;
    t->h = d;
    t->j = 1;
}
