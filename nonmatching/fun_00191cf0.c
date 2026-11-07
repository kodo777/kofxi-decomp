/* NON-MATCHING best attempt: best 90.7%: func_00191D00 (state machine 2/1/0). Target tests ==2, ==1, ==0 with beqzl to the state-0 block and 'b end' (ld ra in delay) fallthrough; ours emits bnezl to epilogue. Tried switch, if/else chain, != 2 nesting, goto l1, trailing else return. */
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

/* func_00191D00 0x191D00 */
void func_00191D00(Tk191cf0 *t)
{
    St191cf0 *s = t->st;
    if (s->state != 2) {
        if (s->state == 1) {
            goto l1;
        } else if (s->state == 0) {
            FUN_00323890(14, 1, 2);
            s->state = 1;
l1:
            if (FUN_00323b40(14, 2)) {
                s->state = 2;
            }
        } else {
            return;
        }
    } else {
        task_create(FUN_00192190, s_3de8c0, 57, 3, 0)->st->state = 0;
        g_1d4d918 |= 8;
        FUN_00155ca0(t);
    }
}
