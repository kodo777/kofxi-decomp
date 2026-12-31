#include "symbols.h"

/* practice_inputPaletteOpenExit 0x33BB30, 16 bytes */
/* desc: Last state of the task that opens the practice input palette directly (practice_inputPaletteOpenTask): sets the pause flag and destroys the
 * task. */
void practice_inputPaletteOpenExit(Task *task)
{
    g_9e9738 = 1;
    task_destroy(task);
}
