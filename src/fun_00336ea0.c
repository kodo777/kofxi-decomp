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


extern char s_404b90[];

/* pause_createItemTask 0x336EA0, 160 bytes */
/* desc: Creates a pause menu item task named PAUSE with its type, index, start position and target x. */
void pause_createItemTask(void (*fn)(void), char v, char a, short b, short c, int d)
{
    TaskData *t = task_create(fn, s_404b90, 0, 52, 0)->work;
    t->e = v;
    t->i = v;
    t->a = a;
    t->c = b;
    t->d = c;
    t->b = 0;
    t->g = 48;
    t->h = d;
    t->j = 0;
}
