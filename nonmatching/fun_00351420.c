/* NON-MATCHING best attempt: best 63.0%: same instruction count; scheduling/reg alloc differs (target hoists lui/addiu for 4 separate bases g_9bdb78/79/7a/9bdcac, ours orders differently). Tried Side struct, int-address macros, separate extern arrays with locals/pointer m, store order variants. */
#include "symbols.h"
#include "scene.h"

extern void FUN_00350dc0(void);
extern int FUN_002ed2f0(unsigned char *p, int n, unsigned char *a, unsigned char *b);
extern unsigned char g_9bdb79[];
extern unsigned char g_9bdb7a[];
extern unsigned char g_9bdcac[];

/* FUN_00351420 0x351420, 240 bytes */
int FUN_00351420(void)
{
    unsigned char buf[4];
    unsigned char t[4];
    unsigned char c;
    int o;
    unsigned char *m;

    FUN_00350dc0();
    if (FUN_002ed2f0(buf, 4, t, &c) != 0 && c != g_9e9490) {
        o = g_9e9488 * 0x248;
        (*((unsigned char *)&g_sides[0].b28 + o)) = buf[0];
        g_9bdb79[o] = buf[1];
        g_9bdb7a[o] = buf[2];
        m = g_9bdcac + o;
        m[buf[0] << 5] = 0;
        m[buf[1] << 5] = 1;
        m[buf[2] << 5] = 2;
        return 1;
    }
    return 0;
}
