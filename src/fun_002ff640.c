#include "symbols.h"

/* save_readFiles 0x2FF640, 80 bytes */
/* desc: Reads the save files and shows the success or failure message. */
void save_readFiles(void)
{
    if (save_readSysFiles() > 0) {
        menu_showMessageTimed(14, 0);
    } else {
        menu_showMessageConfirm(17, save_readAskStart);
    }
}
