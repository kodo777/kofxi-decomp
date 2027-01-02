/* Two small deferred-call queues in bss (third struct pass, 2026-11-06). Each is a count byte followed by fixed-size records;
 * a push function stores one record at [n] and increments n, a flush function walks the n records, calls a handler per record and
 * clears n. The count and the records must be one object: the push functions reload n after the record stores (the stores may alias
 * it), which is what made callQueueB_push / callQueueA_push match.
 * Layout confirmed (offsets, strides, reload); capacities from the next symbol (0x9B44D0, 0x9B4508): guess. Meaning: guess. */
#ifndef CALLQ_H
#define CALLQ_H

/* 0x9B44A0: pushed by callQueueA_push(a, b), flushed by callQueueA_flush: FUN_0014e3f0(rec.arg, ((int *)rec.task)[4]) */
typedef struct CallRecA { int task; int arg; } CallRecA;
typedef struct CallQueueA {
    unsigned char n;           /* 0x00 record count (confirmed u8) */
    char pad01[3];
    CallRecA rec[5];           /* 0x04 stride 8 (confirmed); 5 = room up to 0x9B44D0 (guess) */
} CallQueueA;

/* 0x9B44D0: pushed by callQueueB_push(a, b, c, d), flushed by callQueueB_flush: fx_runCommand((u16)rec.b, rec.a, rec.c, rec.d) */
typedef struct CallRecB { int a; int b; short c; short d; } CallRecB;
typedef struct CallQueueB {
    unsigned char n;           /* 0x00 record count (confirmed u8) */
    char pad01[3];
    CallRecB rec[4];           /* 0x04 stride 12 (confirmed); 4 = room up to 0x9B4508 (guess) */
} CallQueueB;

extern CallQueueA g_callQueueA;  /* 0x9B44A0 (guess) */
extern CallQueueB g_callQueueB;  /* 0x9B44D0 (guess) */
#endif
