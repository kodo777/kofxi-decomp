/* NON-MATCHING best attempt: Target loads counter once (index), stores a0/a1 to two separate symbols g_9b44a4/g_9b44a8 (stride 8), reloads counter for ++. Tried: struct array, two Slot arrays (best, 20.6%, no reload), local idx, single struct incl. counter, volatile counter (extra loads). Counter reload without extra load not reproduced. */
typedef struct { int v; int pad; } Slot;
extern volatile unsigned char g_callQueueA;
extern Slot g_9b44a4[];
extern Slot g_9b44a8[];

/* FUN_0015ee90 0x15EE90, 80 bytes */
int FUN_0015ee90(int a, int b)
{
    g_9b44a4[g_callQueueA].v = a;
    g_9b44a8[g_callQueueA].v = b;
    g_callQueueA += 1;
    return 0;
}
