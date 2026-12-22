extern s8 gDsQueue[];
extern s32 gDsQueueHead[];
extern s32 gDsQueueCurrentSlot;

/**
 * Pops completed DS command-queue entries from the head, clearing each 0x18-byte slot and advancing
 * the head/count until the next queued command differs, then syncs gDsQueueCurrentSlot.
 */
void dsCQPop(void) {
    s32 *headIndexPtr;
    s32 *countPtr;
    u8 *queueBase;
    s32 *headPtr;
    s32 poppedId;
    s32 i;
    u8 *bytePtr;
    u8 *entry;

    headIndexPtr = gDsQueueHead;
    countPtr = headIndexPtr + 2;
    queueBase = (u8 *)headIndexPtr - 0xC0;
    poppedId = *(s32 *)(gDsQueue + (*headIndexPtr * 0x18));
    headPtr = headIndexPtr;
loop_1:
    if (*countPtr > 0) {
        i = 3;
        entry = (void *)((gDsQueueHead[0] * 0x18) + (s32)queueBase);
        bytePtr = (void *)((3) + (s32)entry);
        *(s32 *)entry = 0;
        *(u8 *)(entry + 4) = 0;
        do {
            *(u8 *)(bytePtr + 5) = 0;
            i -= 1;
            bytePtr -= 1;
        } while (i >= 0);
        *(s32 *)(entry + 0xC) = 0;
        *(s32 *)(entry + 0x10) = 0;
        *(s32 *)(entry + 0x14) = 0;
        *headPtr += 1;
        if (*headPtr >= 8) {
            *headPtr = 0;
        }
        *(headPtr + 2) -= 1;
        if (*(s32 *)(gDsQueue + (*headPtr * 0x18)) == poppedId) {
            goto loop_1;
        }
    }
    gDsQueueCurrentSlot = gDsQueueHead[0];
}
