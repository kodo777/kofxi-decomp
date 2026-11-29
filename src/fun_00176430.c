#include "symbols.h"
extern void result_setDataPointers(int);
extern void result_loadStartBankLoad(int);

/* desc: task state that sets the data pointers then advances */
void result_loadSetupData(int *p)
{
    int v = p[4];
    result_createReadTasks();
    result_setDataPointers(v);
    scene_change(result_loadStartBankLoad, (int)p);
}
