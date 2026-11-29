#include "symbols.h"

/* desc: Returns the OR of the four per-side flag bytes that gate the stage edge handling. */
unsigned char stage_getCombinedSideFlags(void) {
    return g_1dc0378[0] | g_1dc0379 | g_1dc037a | g_1dc037b;
}
