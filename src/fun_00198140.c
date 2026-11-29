#include "symbols.h"
typedef struct {
    int  a;
    char name[0x20];
    int  b;
    int  c;
    char e;
} TD;
void file_createLoadFileTask(int a0, int *out, int a2);
void file_createLoadFileToBufferTask(int a0, int *out, int a2);

/* file_createLoadFileTask 0x198140, 192 bytes */
/* desc: Creates the "LoadFile" task that loads the named file into a newly allocated block. */
void file_createLoadFileTask(int a0, int *out, int a2)
{
    Task *t = task_create(file_LoadFileTask, "LoadFile", 63, 60, 0);
    TD *d;
    if (t == 0) {
        *out = -3;
        return;
    }
    d = t->work;
    d->a = 0;
    d->e = 0;
    mem_setBytes(d->name, 0, 32);
    FUN_00129f70(d->name, a0);
    d->b = a2;
    if (out != 0) {
        d->c = (int)out;
        *out = -2;
        return;
    }
    d->c = 0;
}
/* file_createLoadFileToBufferTask 0x198200, 192 bytes */
/* desc: Creates the "LoadFile" task in the mode that loads into the already allocated destination block. */
void file_createLoadFileToBufferTask(int a0, int *out, int a2)
{
    Task *t = task_create(file_LoadFileTask, "LoadFile", 63, 60, 0);
    TD *d;
    if (t == 0) {
        *out = -3;
        return;
    }
    d = t->work;
    d->a = 0;
    d->e = 1;
    mem_setBytes(d->name, 0, 32);
    FUN_00129f70(d->name, a0);
    d->b = a2;
    if (out != 0) {
        d->c = (int)out;
        *out = -2;
        return;
    }
    d->c = 0;
}
