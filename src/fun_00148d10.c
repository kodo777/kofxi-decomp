#include "symbols.h"

extern int FUN_00143850(char *p, unsigned short v);

/* FUN_00148d10 0x148D10, 176 bytes */
int FUN_00148d10(unsigned short *a, char *b)
{
    unsigned char t = *(unsigned char *)(b + 100);
    unsigned short v = *a;

    switch (t) {
    case 0:
        if (*(short *)(b + 136) == *(short *)b && *(short *)(b + 138) == *(short *)(b + 2)) {
            FUN_00143850(b, v);
        }
        break;
    case 1:
        if (*(short *)(b + 136) == *(short *)b) {
            FUN_00143850(b, v);
        }
        break;
    case 2:
        if (*(short *)(b + 138) == *(short *)(b + 2)) {
            FUN_00143850(b, v);
        }
        break;
    }
    return 1;
}
