#include "symbols.h"

typedef struct TaskData {
    char a;
    char b;
    short c;
    short d;
    char pad6[6];
    int e;
    char pad10[4];
    int g;
    int i;
    int h;
    char pad20[12];
    int j;
} TaskData;

typedef struct TaskObj {
    char pad[0x10];
    TaskData *data;
} TaskObj;

extern TaskObj *task_create(int, char *, int, int, int);
extern char s_404648[];

/* FUN_0032ff70 0x32FF70, 160 bytes */
void FUN_0032ff70(int a0, char a1, char a2, short a3, short a4, int a5)
{
    TaskData *p = task_create(a0, s_404648, 0, 0x34, 0)->data;
    p->e = a1;
    p->h = a1;
    p->a = a2;
    p->c = a3;
    p->d = a4;
    p->b = 0;
    p->g = 0x30;
    p->i = a5;
    p->j = 0;
}
