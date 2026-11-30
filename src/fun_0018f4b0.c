#include "symbols.h"
extern void file_createLoadFileTask(int a0, int *out, int *a2);
extern void file_resetLoadStatus(void);
extern int g_9bd430[32];

/* desc: Starts loading a list of files into the load buffers and returns 1 once all loads have finished. */
int file_loadListStep(int *p, int n)
{
    int i;
    int *b;
    int *a;
    signed char r;
    if (file_getLoadStatus(0, n - 1) == -1) {
        i = 0;
        if (n > 0) {
        b = g_9bbb70;
        a = g_9bd430;
        do {
            file_createLoadFileTask(*p, a, b);
            p++;
            b++;
            a++;
            i++;
        } while (i < n);
        }
    }
    r = file_getLoadStatus(0, n - 1);
    if (r == -1 || r == -6) {
        slots32_release();
        file_resetLoadStatus();
        return 1;
    }
    return 0;
}
