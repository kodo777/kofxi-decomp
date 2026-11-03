#include "symbols.h"

extern char s_3ef830[];
extern char s_1c09c10[];
extern char s_1c09c00[];
extern void FUN_0021fb60(char *a, char *b, char *c);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00209b70(void);

typedef struct { unsigned short timer; unsigned short b; } Tmr209b00;

/* fun_00209b00 0x209B00, 112 bytes */
void FUN_00209b00(void)
{
    volatile Tmr209b00 *t = (volatile Tmr209b00 *)&g_1dfbe90;
    t->timer--;
    if (t->timer == 0) {
        FUN_0021fb60(s_3ef830, s_1c09c10, s_1c09c00);
        FUN_002099d0(FUN_00209b70);
        FUN_00209b70();
    }
}
