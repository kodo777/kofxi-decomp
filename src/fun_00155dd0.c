#include "symbols.h"

typedef struct T {
    int a0;
    int id;
    void (*fn)(struct T *);
    int f0c;
    int f10;
    struct T *next;
    int f18;
    int f1c;
    short f20;
    char name[1];
} T;
extern int g_92f770;
extern int g_92f370[256];
extern char s_3dd248[];
int FUN_00129e28(char *a, char *b);
void FUN_00156200(void);

/* FUN_00155dd0 0x155DD0, 528 bytes */
void FUN_00155dd0(void)
{
    int i;
    T *t;
    T *n;
    g_92f770 = 0;
    for (i = 0; i < 256; i++) {
        t = (T *)g_9affd0[i][0];
        g_92f370[i] = 0;
        while (t != 0) {
            n = t->next;
            if (g_9e9738 != 0) {
                if (FUN_00129e28(t->name, s_3dd248) != 0) {
                    if (t->f20 != -1) {
                        if (n != t->next) n = t->next;
                    }
                    t = n;
                } else {
                    if (t->f20 != -1) {
                        t->fn(t);
                        if (t->f20 >= 0) {
                            t->f20 = t->f20 + 1;
                            if (t->f20 >= 100) t->f20 = 100;
                        }
                        g_92f370[i]++;
                        g_92f770++;
                    }
                    if (t->f20 != -1) {
                        if (n != t->next) n = t->next;
                    }
                    t = n;
                }
            } else {
                if (t->f20 != -1) {
                    t->fn(t);
                    if (t->f20 >= 0) {
                        t->f20 = t->f20 + 1;
                        if (t->f20 >= 100) t->f20 = 100;
                    }
                    g_92f370[i]++;
                    g_92f770++;
                }
                if (t->f20 != -1) {
                    if (n != t->next) n = t->next;
                }
                t = n;
            }
        }
    }
    FUN_00156200();
}
