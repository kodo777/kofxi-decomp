/* Task records (0x34 bytes): a pool of 256 (g_9b07e0, task_popFreeSlot/task_pushFreeSlot), linked per priority list in
   g_9affd0[prio] (head, tail), run each frame by task_runAll in list order 0..255. docs/PASS-PLAN.md T1. */
#ifndef TASK_H
#define TASK_H

typedef struct Task {
    int f00;                    /* 0x00 cleared by task_create */
    int prio;                   /* 0x04 list index (0..255) into g_9affd0 */
    void (*fn)(struct Task *);  /* 0x08 called every frame with the task */
    int f0c;                    /* 0x0C cleared by task_create */
    void *work;                 /* 0x10 work area (task_create's size argument, zeroed; 0 if size is 0); freed on unlink */
    struct Task *next;          /* 0x14 */
    struct Task *prev;          /* 0x18 */
    int arg;                    /* 0x1C task_create's last argument (often a parent task or its work area) */
    short age;                  /* 0x20 frames run, capped at 100; -1 = unlinked */
    char name[16];              /* 0x22 15 characters + NUL */
} Task;

/* fn is `void *` so any task function or table entry can be passed (CW rejects `void (*)(void)` for a typed
   function-pointer parameter). Returns 0 when prio >= 256, the pool is empty or the work area cannot be allocated. */
Task *task_create(void *fn, char *name, int prio, int size, int arg);

#endif
