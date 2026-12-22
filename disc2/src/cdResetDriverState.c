void cdIntToPos();
extern s32 gCdCommandQueue[];
extern s8 g_cdCommand;
extern s32 gCdParamPtr[];
extern s32 cdIntrMode[5];
extern s8 gCdLastCommand;
extern s8 gCdDriveStatus;
extern s8 gCdSeekCommand;
extern s8 gCdTransferCommand;
extern s8 sCdPlaying;
extern s8 sCdSeeking;
extern s8 sCdReading;
extern s8 sCdMotorOn;
extern s32 gCdTimeout;
extern s32 gCdSuccessCount;
extern s32 g_cdErrorTimer;
extern s32 g_cdErrorTimerReload;

/**
 * Reset the CD drive driver state: clear the command and parameter buffers,
 * set default seek parameters, clear status and command variables, switch the
 * motor off, reset the timeout and error counters, and initialise the success
 * count to one. Called at CD driver startup.
 */
void cdResetDriverState(void) {
    u8 *p;
    s32 i;
    s32 j;
    u8 *q;

    gCdCommandQueue[0] = 0;
    i = 3;
    p = (u8 *)&gCdCommandQueue[0] + 8;
    g_cdCommand = 0;
    do {
        *p = 0;
        i -= 1;
        p -= 1;
    } while (i >= 0);
    gCdParamPtr[0] = 0;
    i = 7;
    q = (u8 *)&gCdParamPtr[0] + 0xB;
    do {
        *q = 0;
        i -= 1;
        q -= 1;
    } while (i >= 0);
    cdIntrMode[0] = 0;
    cdIntrMode[1] = 2;
    cdIntrMode[2] = 0xE;
    cdIntrMode[3] = 0x15;
    cdIntrMode[4] = 0;
    gCdLastCommand = 0;
    gCdDriveStatus = 0;
    cdIntToPos(0, (u8 *)&cdIntrMode[0] + 0x16);
    gCdSeekCommand = 0;
    gCdTransferCommand = 0;
    sCdPlaying = 0;
    sCdSeeking = 0;
    sCdReading = 0;
    sCdMotorOn = 0;
    gCdTimeout = 0;
    gCdSuccessCount = 1;
    g_cdErrorTimer = 0;
    g_cdErrorTimerReload = 0;
}
