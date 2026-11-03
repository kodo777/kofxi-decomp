#include "symbols.h"

typedef struct { int a; signed char b; } Ent322a70;
extern Ent322a70 g_1dcf040[];
void FUN_0018f420(void *);

/* fun_00322a70 0x322A70, 112 bytes */
void FUN_00322a70(void)
{
    int i;
    for (i = 0; i < 3; i++) {
        if (g_1dcf040[i].b != 0) {
            FUN_0018f420(&g_1dcf040[i]);
        } else {
            g_1dcf040[i].a = 0;
        }
    }
}
