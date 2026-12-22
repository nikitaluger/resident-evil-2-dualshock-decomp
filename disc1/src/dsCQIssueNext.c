extern s32 gDsQueueCurrentSlot;
extern u8 gDsQueueCount[];
s32 CdSystemStatus(s32 index);
void dsCQIssue(u8 cmdCode, s32 param);

/* One slot of the Ds CD command queue (8 slots of 0x18 bytes). */
typedef struct {
    s32 cmdId;                     /* 0x00: command id, 0 when the slot is free */
    u8 cmdCode;                    /* 0x04: CD command code */
    u8 pad05[7];                   /* 0x05 */
    s32 param;                     /* 0x0C: command parameter */
    void (*callback)(s32, u8 *);    /* 0x10 */
    s32 retries;                   /* 0x14 */
} DsQueueEntry;

/**
 * Starts the next queued CD command when the drive is ready: if the queue is
 * non-empty and the current slot holds a command, it issues that command's
 * code and parameter. The drive status is checked again right before using the
 * slot because it may have changed in between.
 */
void dsCQIssueNext(void) {
    s32 cdCommandStatusCode;
    register s32 *pendingCount;
    DsQueueEntry *entry;

    cdCommandStatusCode = CdSystemStatus(0);
    if (cdCommandStatusCode == 1) {
        pendingCount = gDsQueueCount;
        if ((*pendingCount > 0) && (CdSystemStatus(0) == cdCommandStatusCode)) {
            entry = (DsQueueEntry *)((u8 *)gDsQueueCount - 0xC8 + gDsQueueCurrentSlot * 0x18);
            if (entry->cmdId != 0) {
                dsCQIssue(entry->cmdCode, entry->param);
            }
        }
    }
}
