#include "symbols.h"

extern void file_resetLoadStatus(void);
extern signed char g_9bd570;
extern int g_9bd510;

/* file_loadMesDataTask 0x19BE70, 224 bytes */
/* desc: task that loads the language-specific message data file and publishes its buffer */
void file_loadMesDataTask(void *arg)
{
    struct { char pad[1]; unsigned char st; unsigned char idx; } *p = *(void **)((char *)arg + 0x10);
    int t;

    switch (p->st) {
    case 0:
        file_resetLoadStatus();
        g_9bd570 = 0;
        g_9bd4d8 = 0;
        g_9bd4e0 = 0;
        p->st = 1;
    case 1:
        g_9bd570 = file_stepLoadMesFile(file_getMesDataId(p->idx), 1);
        if (g_9bd570 == 1) {
            t = g_9bd4d8;
            g_9bd510 = t;
            g_9bd4d8 = 0;
            g_9bd514 = t;
            g_9bd4f8 = 1;
            task_destroy(arg);
        }
    }
}
