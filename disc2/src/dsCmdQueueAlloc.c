/* identical to func_80089BD4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern s32 dsCmdHead;
extern s32 dsCmdCount;
/**
 * Returns the next free slot in the 8-entry CD command ring buffer, or NULL when the queue is full.
 * Entries are allocated in order from the queue head, wrapping at 8.
 */
void *dsCmdQueueAlloc(void) {
    s32 *count = &dsCmdCount;
    s32 idx;
    if (*count >= 8) return NULL;
    idx = dsCmdHead + *count;
    if (idx >= 8) idx -= 8;
    return (void *)((u8 *)&dsCmdCount - 0xC8 + idx * 0x18);
}
