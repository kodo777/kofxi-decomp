#include "symbols.h"
extern void pause_close(void);
extern void pause_setPage(void *a);

/* fun_003058e0 0x3058E0, 96 bytes */
/* desc: Leaves the command list page, going to the page for pause type 9 or closing the pause. */
void pause_leaveCommandList(void)
{
    if (g_9e95c0 == 9) {
        g_1dde818 = 1;
        pause_setPage((void *)pause_practiceMenuPage);
    } else {
        g_9e95c0 = 0;
        pause_close();
    }
}
