#include "symbols.h"

typedef struct {
    int pad0;
    int pad4;
    int a;
    int b;
    int c;
    int d;
} TaskData;

typedef struct {
    char      pad[16];
    TaskData *data;
} Task;

extern unsigned char g_1dfbf18;
extern char s_405580[];
extern char s_352240[];
extern void FUN_00331180(void);
extern void scene_MainMenu_E(void);
extern void FUN_00301fd0(void);
extern void FUN_0030d680(int a, TaskData *b);
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);

/* FUN_003540b0 0x3540B0, 176 bytes */
void FUN_003540b0(void)
{
    TaskData *d;
    int v;
    scene_MainMenu_E();
    FUN_00301fd0();
    g_1dde818 = 0;
    g_1dde820 = 19;
    d = task_create(FUN_00331180, s_405580, 0, 52, 0)->data;
    v = g_1ddea78;
    d->a = v;
    d->c = 90;
    d->b = 1;
    d->c = 0;
    d->d = 0;
    FUN_0030d680(v, d);
    g_gameMode = 7;
    g_1dfbf18 = 1;
    FUN_00156380((int)s_352240);
}
