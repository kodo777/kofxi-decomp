#include "symbols.h"

typedef struct {
    short a, b;
    unsigned short c, d, e;
} Args147710;

/* desc: identical body to bullet_cmdSetSpawnArea apart from how the arguments are typed. */
int bullet_cmdSetSpawnArea_2(Args147710 *p) {
    g_415cc8 = p->a;
    g_415cca = p->b;
    g_415ccc = p->c;
    g_415cce = p->d;
    g_415cd0 = p->e;
    return 5;
}
