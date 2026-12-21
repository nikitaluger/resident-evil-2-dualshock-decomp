extern u8 *gCdStatusReg;
extern u8 g_cdStatBlock[];
extern s32 g_cdResult;
extern s32 g_cdReadyResult;
extern void (*g_cdSyncCallback)(u8 arg0, s32 *arg1);
extern void (*g_cdReadyCallback)(u8 arg0, s32 *arg1);
s32 cdInterruptHandler(void);

/**
 * CD interrupt handler: drains cdInterruptHandler results, dispatches the ready
 * callback (bit 2 set) with g_cdStatBlock[0] and g_cdReadyResult, and the sync
 * callback (bit 1 set) with g_cdStatBlock[-1] and g_cdResult, then writes the
 * masked status back to gCdStatusReg.
 */
void cdInterruptDispatch(void) {
    s32 intr;
    u8 status;
    u8 *statPtr;
    u8 *prevPtr;

    statPtr = g_cdStatBlock;
    prevPtr = statPtr - 1;
    status = *gCdStatusReg & 3;
    while ((intr = cdInterruptHandler()) != 0) {
        if (intr & 4) {
            if (g_cdReadyCallback != NULL) {
                g_cdReadyCallback(*statPtr, &g_cdReadyResult);
            }
        }
        if (((intr & 2) != 0) && (g_cdSyncCallback != NULL)) {
            g_cdSyncCallback(*prevPtr, &g_cdResult);
        }
    }
    *gCdStatusReg = status;
}
