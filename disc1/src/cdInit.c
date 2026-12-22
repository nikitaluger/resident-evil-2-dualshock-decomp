void ResetCallback(void);
void InterruptCallback(s32 arg0, void *arg1);
void cdInterruptHandler(void);
s32 CdSync(s32 arg0, s32 arg1);
s32 cdIssueCommandSync(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void biosB0Printf(void *arg0);
void biosA0Printf(void *arg0, void *arg1);

extern u8 D_800121F0[];
extern u8 D_800121FC[];
extern s32 gCdCallbackSync;
extern s32 gCdCallbackReady;
extern s32 gCdStatus;
extern s32 gCdStatusCode2;
extern s8 gCdMode;
extern s8 gCdCommand;
extern s8 *gCdReg0;
extern s8 *gCdReg2;
extern u8 *gCdReg3;
extern s32 *gComDelay;
extern volatile s8 gCdIntr;
extern volatile u8 gCdIntrReadyStatus;
extern volatile u8 gCdIntrCommandStatus;
extern u8 gCdDebugInfoTable[];

/**
 * Initializes the CD subsystem: prints the CD debug banner, clears the driver state and callbacks,
 * resets the CDROM registers and interrupt flags, installs the CD interrupt handler and issues the
 * init/standby commands. Returns 0 on success or -1 when a command or sync fails.
 */
s32 cdInit(void) {
    biosB0Printf(D_800121F0);
    biosA0Printf(D_800121FC, gCdDebugInfoTable);
    gCdCommand = 0;
    gCdMode = 0;
    gCdCallbackReady = 0;
    gCdCallbackSync = 0;
    gCdStatusCode2 = 0;
    gCdStatus = 0;
    ResetCallback();
    InterruptCallback(2, cdInterruptHandler);
    *gCdReg0 = 1;
    if (*gCdReg3 & 7) {
        do {
            *gCdReg0 = 1;
            *gCdReg3 = 7;
            *gCdReg2 = 7;
        } while (*gCdReg3 & 7);
    }
    gCdIntrCommandStatus = 0;
    gCdIntrReadyStatus = gCdIntrCommandStatus;
    (*(volatile s8 *)((char *)gCdDebugInfoTable - 0x4)) = 2;
    *gCdReg0 = 0;
    *(volatile u8 *)gCdReg3 = 0;
    *(volatile s32 *)gComDelay = 0x1325;
    cdIssueCommandSync(1, 0, 0, 0);
    if (gCdStatus & 0x10) {
        cdIssueCommandSync(1, 0, 0, 0);
    }
    if (cdIssueCommandSync(0xA, 0, 0, 0) != 0) {
        return -1;
    }
    if (cdIssueCommandSync(0xC, 0, 0, 0) != 0) {
        return -1;
    }
    return -(CdSync(0, 0) != 2);
}
