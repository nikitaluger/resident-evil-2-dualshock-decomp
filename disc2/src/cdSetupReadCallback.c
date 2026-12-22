/* identical to func_8008C84C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern s32 sCdReadSector;
extern s32 cdReadLastSector;
extern s32 cdReadCallback;
extern s32 cdReadRestart;
extern s32 cdReadRetries;
extern s32 gCdPrevSyncCallback;
extern s32 gCdReadBusyFlag;
s32 cdSetSyncCallback(void *arg0);
void cdReadSyncCallback(void);

/**
 * Installs the CD sector-read sync callback and resets read state (sector,
 * last sector, restart, retries), only when not already busy; returns the
 * previous sync callback or 0 if busy.
 */
s32 cdSetupReadCallback(s32 callback, s32 retries) {
    s32 *busyFlag;
    s32 prevCallback;

    busyFlag = &gCdReadBusyFlag;
    if (*busyFlag != 1) {
        cdReadCallback = callback;
        sCdReadSector = -1;
        cdReadLastSector = 0;
        cdReadRestart = 0;
        cdReadRetries = retries;
        prevCallback = cdSetSyncCallback((void *)cdReadSyncCallback);
        gCdPrevSyncCallback = prevCallback;
        *busyFlag = 1;
        return prevCallback;
    }
    return 0;
}
