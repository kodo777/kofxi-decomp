#include "symbols.h"

void FUN_001a0c70(int arg0) {
    unsigned char bit = 1 << (arg0 & 0xFF);
    g_9bdae0 &= 0xFC;
    g_9bdad8 &= (unsigned char)~bit;
}
