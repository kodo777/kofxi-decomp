#include "symbols.h"

extern short g_415960;
extern short g_415970;
extern short g_415972;
extern short g_415978;
extern short g_41597a;

/* menu_resetSelectTimers 0x130800, 64 bytes */
/* desc: sets the select-screen countdowns and clears the timeout flag; called by the select scene inits */
void menu_resetSelectTimers(void)
{
    g_41597a = 90;
    g_415978 = 20;
    g_415972 = 60;
    g_415970 = 10;
    g_415960 = 0;
}
