/* NON-MATCHING best attempt: best ~85%: body matches except the b07 (0x92F35F) 3-way branch shape: target beql/beql/beqzl with delay-slot stores, ours bnel+b; tried if/else chain, switch, switch w/ returns, sequential ifs */
#include "symbols.h"

typedef struct {
    short a;
    short b;
    char  pad[0x22];
    short c;
} TaskData;

typedef struct {
    char      pad[16];
    TaskData *data;
} Task;

extern char s_3dd6c8[];
extern char *g_9bd510;
extern unsigned int g_9bae00;
extern void FUN_0019adf0(void);
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);

/* FUN_001765d0 0x1765D0, 192 bytes */
void FUN_001765d0(void)
{
    char *base = g_9baf68;
    TaskData *d;
    int *off = (int *)(base + 20);
    if (*off != 0) {
        g_9bb578 = 1;
        g_9bd510 = base + *off;
        g_9bae00 = g_9bae00 & 0x7fffffff;
        d = task_create(FUN_0019adf0, s_3dd6c8, 65, 1596, 0)->data;
        g_9ba344 = d;
        d->a = 16;
        d->b = 380;
        if (g_settings.b07 == 2) {
            d->c = 2;
            return;
        }
        if (g_settings.b07 == 1) {
            d->c = 0;
            return;
        }
        if (g_settings.b07 == 0) {
            d->c = 1;
        }
    }
}
