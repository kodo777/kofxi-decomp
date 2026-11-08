#include "symbols.h"

typedef struct {
    int pad[4];
    int *data;
} Task;

extern char s_3dd458[];
extern void FUN_0016aa50(void);
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern volatile char g_9b4820;

/* FUN_0016a950 0x16A950, 256 bytes */
void FUN_0016a950(short a, short b, short c, short d, int e, int f, int g, short h, int i)
{
    int *p;
    g_9b4820 = 0;
    p = task_create(FUN_0016aa50, s_3dd458, 10, 32, i)->data;
    p[0] = a << 16;
    p[1] = b << 16;
    p[2] = c << 16;
    p[3] = d << 16;
    p[4] = e;
    p[5] = f;
    p[6] = g;
    p[7] = h;
}
