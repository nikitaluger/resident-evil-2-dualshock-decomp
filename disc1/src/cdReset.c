extern s8 *gCdReg0;
extern s8 *gCdReg2;
extern u8 *gCdReg3;
extern volatile s32 *gComDelay;
extern volatile s8 gCdIntrSyncStatus[];
extern volatile u8 gCdIntrReadyStatus;
extern u8 gCdIntrCommandStatus;

/**
 * Resets the CDROM drive controller: acknowledges any pending drive interrupts, clears the interrupt
 * status mirrors, and restores the default COM_DELAY bus timing.
 */
void cdReset(void) {
    *gCdReg0 = 1;
    if (*gCdReg3 & 7) {
        do {
            *gCdReg0 = 1;
            *gCdReg3 = 7;
            *gCdReg2 = 7;
        } while (*gCdReg3 & 7);
    }
    *(volatile u8 *)&gCdIntrCommandStatus = 0;
    gCdIntrReadyStatus = *(volatile u8 *)&gCdIntrCommandStatus;
    gCdIntrSyncStatus[0] = 2;
    *gCdReg0 = 0;
    *gCdReg3 = 0;
    *gComDelay = 0x1325;
}
