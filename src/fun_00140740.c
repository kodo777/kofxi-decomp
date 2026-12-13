#include "symbols.h"

extern void com_inputComboCommand(unsigned int n, char *b);

/* com_startComboOp 0x140740, 16 bytes */
/* desc: Forwards to com_inputComboCommand; the entry the computer and practice dummy code calls to issue a roll, shift or other
 * button combination. */
void com_startComboOp(unsigned int n, char *b)
{
    com_inputComboCommand(n, b);
}
