#include "symbols.h"

typedef struct { unsigned char b; char pad[79]; } E80;
typedef struct { unsigned short h; char pad[0x246]; } E248;
extern E248 g_9bdb64[];
extern E80 D_9BB6F4[];
extern int FUN_0017c410(int);

void FUN_0019ee70(unsigned char a)
{
    int i = a;
    int r = FUN_0017c410(g_9bdb64[i].h);
    if (r < 10) {
        unsigned char *p = &g_9bda58[i];
        unsigned char t;
        g_9bb820[i] = r;
        t = *p;
        D_9BB6F4[i].b = 0;
        *p = t | 2;
    }
}
