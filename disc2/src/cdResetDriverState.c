void cdIntToPos();
extern s32 D_800AD1F4[];
extern s8 g_cdCommand;
extern s32 gCdParamPtr[];
extern s32 cdIntrMode[5];
extern s8 gCdLastCommand;
extern s8 cdDriveStatus;
extern s8 cdSeekCom;
extern s8 cdTransferCom;
extern s8 cdStatusPlaying;
extern s8 cdStatusSeeking;
extern s8 cdStatusReading;
extern s8 gCdDriveMotorOn;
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

    D_800AD1F4[0] = 0;
    i = 3;
    p = (u8 *)&D_800AD1F4[0] + 8;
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
    cdDriveStatus = 0;
    cdIntToPos(0, (u8 *)&cdIntrMode[0] + 0x16);
    cdSeekCom = 0;
    cdTransferCom = 0;
    cdStatusPlaying = 0;
    cdStatusSeeking = 0;
    cdStatusReading = 0;
    gCdDriveMotorOn = 0;
    gCdTimeout = 0;
    gCdSuccessCount = 1;
    g_cdErrorTimer = 0;
    g_cdErrorTimerReload = 0;
}
