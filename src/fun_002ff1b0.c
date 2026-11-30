#include "symbols.h"

/* save_writeFiles 0x2FF1B0, 64 bytes */
/* desc: Writes the save files and shows the success or failure message. */
void save_writeFiles(void)
{
    if (save_writeSysFiles() != 0) {
        menu_showMessageTimed(8, 0);
    } else {
        menu_showMessageConfirm(11, 0);
    }
}
