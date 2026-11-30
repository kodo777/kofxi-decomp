#include "symbols.h"

extern char g_9ba7a8[];
extern Task *g_9ba378;
extern Task *g_9ba37c;
extern int  g_9ba790;
extern char g_3dd830[];
extern int  g_3637a0[];
extern char s_3de6a0[];
extern char s_3de6c0[];
extern short g_9bad70;
extern char g_9bad78[];
extern void FUN_001769b0(char *);
extern void file_setLoadHeap(char *);
extern int  FUN_00177750(int, int);

/* result_createReadTasks 0x177F70, 208 bytes */
/* desc: Sets the load heap and creates the DEMO_BEHIND_READ and DEMO_BEHIND_VTRANS tasks. */
void result_createReadTasks(void)
{
    FUN_001769b0(g_9ba7a8);
    file_setUnpackDone();
    FUN_00176ab0(g_9baf68);
    file_setLoadHeap(g_9bad78);
    g_9ba378 = task_create(FUN_00177420, s_3de6a0, 0xFE, 0, 0);
    g_9ba37c = task_create(FUN_001779c0, s_3de6c0, 0xFD, 0, 0);
    if (g_3dd830[g_9bad70] != 0) {
        g_9ba790 = FUN_00177750(g_3637a0[g_9bad70], g_9bad70);
    }
}
