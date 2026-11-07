#include "symbols.h"
extern float rand_unitFloat(void);

int FUN_001486d0(unsigned short *p, char *b)
{
    unsigned short idx = p[0];
    unsigned int n = p[1];
    float r = rand_unitFloat();
    unsigned short v = (unsigned short)((float)n * r);
    ((unsigned short *)(b + 0x406))[idx] = v;
    return 2;
}
