extern s32 gDsQueueHead;
extern s32 gDsQueueCount;
/**
 * Allocates the next free 0x18-byte slot of the 8-entry draw-sync command queue: returns NULL when the
 * queue is full, otherwise the slot at (head + count) wrapped modulo 8.
 */
void *DsCQAlloc(void) {
    s32 *pCount = &gDsQueueCount;
    s32 slot;
    if (*pCount >= 8) return NULL;
    slot = gDsQueueHead + *pCount;
    if (slot >= 8) slot -= 8;
    return (void *)((u8 *)&gDsQueueCount - 0xC8 + slot * 0x18);
}
