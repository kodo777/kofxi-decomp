#include "symbols.h"

/* side_getOpponentIndex 0x189E10, 64 bytes */
/* desc: Maps side 0 to 1 and side 1 to 0. */
int side_getOpponentIndex(int a)
{
    switch (a) {
    case 0:
        return 1;
    case 1:
        return 0;
    }
    return 0;
}
