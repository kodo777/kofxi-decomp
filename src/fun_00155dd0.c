#include "symbols.h"

extern int g_92f770;
extern int g_92f370[256];
extern char s_3dd248[];
int FUN_00129e28(char *a, char *b);

/* task_runAll 0x155DD0, 528 bytes */
/* desc: runs every task in all priority lists, only "PAUSE" tasks when paused, then merges the work heap */
void task_runAll(void)
{
    int i;
    Task *t;
    Task *n;
    g_92f770 = 0;
    for (i = 0; i < 256; i++) {
        t = g_9affd0[i][0];
        g_92f370[i] = 0;
        while (t != 0) {
            n = t->next;
            if (g_9e9738 != 0) {
                if (FUN_00129e28(t->name, s_3dd248) != 0) {
                    if (t->age != -1) {
                        if (n != t->next) n = t->next;
                    }
                    t = n;
                } else {
                    if (t->age != -1) {
                        t->fn(t);
                        if (t->age >= 0) {
                            t->age = t->age + 1;
                            if (t->age >= 100) t->age = 100;
                        }
                        g_92f370[i]++;
                        g_92f770++;
                    }
                    if (t->age != -1) {
                        if (n != t->next) n = t->next;
                    }
                    t = n;
                }
            } else {
                if (t->age != -1) {
                    t->fn(t);
                    if (t->age >= 0) {
                        t->age = t->age + 1;
                        if (t->age >= 100) t->age = 100;
                    }
                    g_92f370[i]++;
                    g_92f770++;
                }
                if (t->age != -1) {
                    if (n != t->next) n = t->next;
                }
                t = n;
            }
        }
    }
    task_mergeFreeWork();
}
