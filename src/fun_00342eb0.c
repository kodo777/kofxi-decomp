#include "symbols.h"

/* desc: Returns true for lobby types other than 0 and 5, which keep the result count sent to the server. */
int net_isCountedLobbyType(void) {
    if (g_1dedd90 == 0) {
        return 0;
    }
    return g_1dedd90 != 5;
}
