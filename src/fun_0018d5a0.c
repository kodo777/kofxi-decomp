#include "symbols.h"
/* file_clearResGroup 0x18D5A0, 160 bytes */
/* desc: Zeroes the four resource pointers of the selected group without freeing them. */
void file_clearResGroup(int i)
{
    switch (i) {
    case 0:
        g_9bbc10[2][0] = 0;
        g_9bbc10[2][1] = 0;
        g_9bbc10[2][2] = 0;
        g_9bbc10[2][3] = 0;
        break;
    case 1:
        g_9bbc10[1][0] = 0;
        g_9bbc10[1][1] = 0;
        g_9bbc10[1][2] = 0;
        g_9bbc10[1][3] = 0;
        break;
    case 2:
        g_9bbc10[0][0] = 0;
        g_9bbc10[0][1] = 0;
        g_9bbc10[0][2] = 0;
        g_9bbc10[0][3] = 0;
        break;
    }
}
