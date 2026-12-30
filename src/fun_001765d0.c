#include "symbols.h"
extern void gfx_mesTextTask(void);

typedef struct {
    short a;
    short b;
    char  pad[0x22];
    short c;
} TaskData;


extern char s_3dd6c8[];
extern char *g_9bd510;
extern unsigned int g_9bae00;

/* result_createMessTask 0x1765D0, 192 bytes */
/* desc: creates MESS TASK from the text offset in the loaded block */
void result_createMessTask(void)
{
    ResData *base = g_9baf68;
    TaskData *d;
    Task *t;
    int *off = &base->mesOff;
    if (*off != 0) {
        g_9bb578 = 1;
        g_9bd510 = (char *)base + *off;
        g_9bae00 = g_9bae00 & 0x7fffffff;
        t = task_create(gfx_mesTextTask, s_3dd6c8, 65, 1596, 0);
        d = t->work;
        g_9ba344 = t;
        d->a = 16;
        d->b = 380;
        switch (g_settings.b07) {
        case 0:
            d->c = 1;
            break;
        case 1:
            d->c = 0;
            break;
        case 2:
            d->c = 2;
            break;
        }
    }
}
