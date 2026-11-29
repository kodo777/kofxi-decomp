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
    char pad20[16];
    int j;
} TaskData;


extern char s_404648[];

/* menu_createLastItemTask 0x330010, 160 bytes */
/* desc: Creates a menu item task like menu_createItemTask but with the flag used for the final item set. */
void menu_createLastItemTask(int a0, char a1, char a2, short a3, short a4, int a5)
{
    TaskData *p = task_create((void *)a0, s_404648, 0, 0x34, 0)->work;
    p->e = a1;
    p->a = a2;
    p->c = a3;
    p->d = a4;
    p->b = 0;
    p->g = 0x30;
    p->i = a5;
    p->j = 1;
}
