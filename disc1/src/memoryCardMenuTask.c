void releaseCdAsyncSlot(void);
s32 getCdAsyncSlotStatus(s32);
void setCdAsyncSlotFlag(s32);
void clearCdAsyncSlotFlag(s32);
void memoryCardMenu(void);
extern s8 gBgChangeFlag;

/**
 * If async slot 0 (or else slot 2) is idle, marks it active, runs the memory card save/load menu, then
 * clears the flag and releases the slot. The slot-2 path also clears gBgChangeFlag.
 */
void memoryCardMenuTask(void) {
    s32 slot;
    if (getCdAsyncSlotStatus(0) == 1) {
        setCdAsyncSlotFlag(0);
        memoryCardMenu();
        slot = 0;
    } else if (getCdAsyncSlotStatus(2) == 1) {
        setCdAsyncSlotFlag(2);
        memoryCardMenu();
        gBgChangeFlag = 0;
        slot = 2;
    } else {
        return;
    }
    clearCdAsyncSlotFlag(slot);
    releaseCdAsyncSlot();
}
