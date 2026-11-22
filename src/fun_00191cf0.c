#include "symbols.h"

typedef struct { char pad[1]; unsigned char state; } St191cf0;
typedef struct Tk191cf0 { char pad[16]; St191cf0 *st; } Tk191cf0;

extern Tk191cf0 *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void FUN_00192190(void);
extern int FUN_00323b40(int, int);
extern char s_3de8c0[];

/* FUN_00191cf0 0x191CF0, 16 bytes */
void FUN_00191cf0(void)
{
    FUN_00323890(0x4A, 1, 2);
}

/* FUN_00191d00 0x191D00 */
void FUN_00191d00(Tk191cf0 *t)
{
    St191cf0 *s = t->st;
    switch (s->state) {
    case 0:
        FUN_00323890(14, 1, 2);
        s->state = 1;
    case 1:
        if (FUN_00323b40(14, 2)) {
            s->state = 2;
        }
        break;
    case 2:
        task_create(FUN_00192190, s_3de8c0, 57, 3, 0)->st->state = 0;
        g_1d4d918 |= 8;
        FUN_00155ca0(t);
        break;
    }
}
