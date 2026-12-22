/* identical to func_800885C8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void resetCallback(void);
void InterruptCallback(s32 arg0, void *arg1);
void cdInterruptDispatch(void);
s32 cdSyncWait(s32 arg0, s32 arg1);
s32 cdCommandWait(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void cdPrintError(void *arg0);
void biosPrintf(void *arg0, void *arg1);

extern u8 D_800121F0[];
extern u8 D_800121FC[];
extern s32 g_cdSyncCallback;
extern s32 g_cdReadyCallback;
extern s32 g_cdLastStatus;
extern s32 g_cdLastResult;
extern s8 gCdMode;
extern s8 gCdCommand;
extern s8 *gCdStatusReg;
extern s8 *gCdParamReg;
extern u8 *gCdReg3;
extern s32 *gComDelay;
extern volatile s8 gCdIntrStatus;
extern volatile u8 g_cdStatBlock;
extern volatile u8 g_cdStatCode;
extern u8 D_800AD08C[];

/**
 * Initialises the CD subsystem: clears the command and callback state, installs the CD interrupt
 * handler, resets the status/ack registers, then sends the CD init and mode commands. Returns 0 on
 * success or -1 if a command or sync wait fails.
 */
s32 cdInit(void) {
    cdPrintError(D_800121F0);
    biosPrintf(D_800121FC, D_800AD08C);
    gCdCommand = 0;
    gCdMode = 0;
    g_cdReadyCallback = 0;
    g_cdSyncCallback = 0;
    g_cdLastResult = 0;
    g_cdLastStatus = 0;
    resetCallback();
    InterruptCallback(2, cdInterruptDispatch);
    *gCdStatusReg = 1;
    if (*gCdReg3 & 7) {
        do {
            *gCdStatusReg = 1;
            *gCdReg3 = 7;
            *gCdParamReg = 7;
        } while (*gCdReg3 & 7);
    }
    g_cdStatCode = 0;
    g_cdStatBlock = g_cdStatCode;
    (*(volatile s8 *)((char *)D_800AD08C - 0x4)) = 2;
    *gCdStatusReg = 0;
    *(volatile u8 *)gCdReg3 = 0;
    *(volatile s32 *)gComDelay = 0x1325;
    cdCommandWait(1, 0, 0, 0);
    if (g_cdLastStatus & 0x10) {
        cdCommandWait(1, 0, 0, 0);
    }
    if (cdCommandWait(0xA, 0, 0, 0) != 0) {
        return -1;
    }
    if (cdCommandWait(0xC, 0, 0, 0) != 0) {
        return -1;
    }
    return -(cdSyncWait(0, 0) != 2);
}
