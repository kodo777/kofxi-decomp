#include "symbols.h"
/* desc: Forwarding wrapper around result_usesClearMesData, used by the load check state. */
char result_checkUsesClearMesData(unsigned char c)
{
    return result_usesClearMesData(c);
}
