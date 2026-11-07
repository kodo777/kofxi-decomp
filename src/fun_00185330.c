#include "symbols.h"

extern unsigned char g_9bdb53[];
extern char g_9bdbc8[];
extern int FUN_00185400(void *p);
extern int FUN_00185420(void *p);

/* FUN_00185330 0x185330, 208 bytes */
short FUN_00185330(unsigned char *arg0)
{
    int o = *arg0 * 0x248;
    int *e = *(int **)(g_9bdbc8 + o + g_9bdb53[o] * 4);
    char *p;
    p = (char *)e[4];
    if (e == 0) {
        return -1;
    }
    if (p == 0) {
        return -1;
    }
    if (*(int *)(p + 0x498) & 0x1800000) {
        int a = FUN_00185400(p) & 0xff;
        int b = FUN_00185420(p) & 0xff;
        short r = (a & 0xff) | b;
        *(int *)(p + 0x498) &= 0xFE7FFFFF;
        return r;
    }
    return -1;
}
