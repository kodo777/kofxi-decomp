#include "symbols.h"

typedef struct {
    char pad0[0x208];
    int f208;
    short f20c;
    short f20e;
    char f210;
    char f211;
    char pad212[2];
    int f214;
    int f218;
    unsigned char f21c;
    char pad21d[3];
    int f220;
    short f224;
    short f226;
    short f228;
    short f22a;
    short f22c;
    char pad22e[2];
    int f230;
    short f234;
    char pad236[2];
    int f238;
    int f23c;
    short f240;
    short f242;
    short f244;
    char pad246[2];
    short f248;
    short f24a;
    short f24c;
    char pad24e[6];
    char f254;
    char pad255[9];
    char f25e;
    char f25f;
    char f260;
} S13b890;

/* com_resetState 0x13B890, 128 bytes */
/* desc: Clears the whole computer-player control block, called on setup and when the character changes. */
void com_resetState(S13b890 *p)
{
    p->f208 = 0;
    p->f20c = 0;
    p->f20e = 0;
    p->f210 = 0;
    p->f211 = 0;
    p->f214 = 1;
    p->f218 = 1;
    p->f21c = 0xFF;
    p->f220 = 0;
    p->f224 = 0;
    p->f226 = 0;
    p->f230 = 0;
    p->f234 = 0;
    p->f238 = 0;
    p->f23c = 0;
    p->f240 = 0;
    p->f242 = 0;
    p->f244 = 0;
    p->f228 = 0;
    p->f22a = 0;
    p->f248 = 0;
    p->f24a = 0;
    p->f22c = 0;
    p->f254 = 0;
    p->f24c = 0;
    p->f25e = 0;
    p->f25f = 0;
    p->f260 = 0;
}
