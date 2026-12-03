#include "symbols.h"

typedef struct {
    int a;
    int b;
    int c;
    int pad[18];
} Msg343740;

/* net_sendRequest1140 0x343740, 96 bytes */
/* desc: Builds a small message with the current id and the argument and sends it with command 0x1140. */
void net_sendRequest1140(int arg)
{
    Msg343740 m;

    FUN_001272d8(&m, 0, sizeof(m));
    m.a = g_3d40b0;
    m.b = arg;
    m.c = 1;
    FUN_0020fe58(g_1ddeab8, 0x1140, &m, sizeof(m));
}
