extern u8 *gCdReg0;
extern u8 gCdIntrReadyStatus[];
extern s32 gCdResultTable;
extern s32 gCdResult1;
extern void (*gCdCallbackSync)(u8 arg0, s32 *arg1);
extern void (*gCdCallbackReady)(u8 arg0, s32 *arg1);
s32 CdInterrupt(void);

/**
 * CDROM interrupt dispatcher: loops while CdInterrupt() reports pending flags, calling the registered
 * ready callback for flag bit 2 (0x4) and the sync callback for bit 1 (0x2), each with its status byte
 * and result buffer. Restores the CDROM register index afterwards.
 */
void cdInterruptHandler(void) {
    s32 intrFlags;
    u8 savedRegIndex;
    u8 *readyStatus;
    u8 *syncStatus;

    readyStatus = gCdIntrReadyStatus;
    syncStatus = readyStatus - 1;
    savedRegIndex = *gCdReg0 & 3;
    while ((intrFlags = CdInterrupt()) != 0) {
        if (intrFlags & 4) {
            if (gCdCallbackReady != NULL) {
                gCdCallbackReady(*readyStatus, &gCdResult1);
            }
        }
        if (((intrFlags & 2) != 0) && (gCdCallbackSync != NULL)) {
            gCdCallbackSync(*syncStatus, &gCdResultTable);
        }
    }
    *gCdReg0 = savedRegIndex;
}
