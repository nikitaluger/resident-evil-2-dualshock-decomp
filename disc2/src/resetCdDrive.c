/* identical to func_80033440 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 vblankTimer(s32 arg0);
extern s32 CdSyncResult(s32, s32);
extern u8 *cdIntToPos(s32 arg0, u8 *arg1);
extern s32 CdControlB(s32 arg0, s32 arg1, s32 arg2);
extern u16 gDoorSectorLo;
extern u8 gDoorSectorHi;
extern u8 gCdPosBuffer[];
extern u8 *gCdResultPtr;

/**
 * Re-initialises the CD drive: switches it to the wanted mode (0x90, or 0xA8
 * when mode is non-zero), waits for the drive to report ready, then seeks back
 * to the first entry of the CD file location table and pauses the drive.
 * Returns 1 once the drive is repositioned, or 0 if it never becomes ready.
 */
s32 resetCdDrive(s32 mode) {
    u8 modeParam;
    s32 retry;
    u8 driveStatus;
    s32 newMode;

    retry = 0;
    if (mode != 0) goto a8;
    newMode = 0x90;
    goto store;
ret0:
    return 0;
a8:
    newMode = 0xA8;
store:
    modeParam = newMode;
    goto main;

wait10:
    vblankTimer(5);
    CdControlB(1, 0, (s32)gCdResultPtr);        /* CdlGetstat */
    retry++;
    driveStatus = *gCdResultPtr;
    if (!(retry < 0x25U)) {
        goto ret0;
    }
check:
    if (driveStatus & 0x10) goto wait10;        /* shell open: poll again */
    if (driveStatus & 2) {                      /* motor on: drive is ready */
        retry = 0;
        goto main;
    }
    retry = 0;
wait2:
    vblankTimer(5);
    CdControlB(1, 0, (s32)gCdResultPtr);        /* CdlGetstat */
    retry++;
    driveStatus = *gCdResultPtr;
    if (!(retry < 0x25U)) {
        goto ret0;
    }
    if (!(driveStatus & 2)) goto wait2;         /* wait for the motor */
    goto main;

main:
    CdControlB(0xE, (s32)&modeParam, (s32)gCdResultPtr);    /* CdlSetmode */
    driveStatus = *gCdResultPtr;
    if (!(driveStatus & 0x15)) {
        vblankTimer(3);
        cdIntToPos((gDoorSectorHi << 16) | gDoorSectorLo, gCdPosBuffer);  /* LBA of the first CD file */
        retry = 2;
        do {
            while (CdSyncResult(1, 0) != retry) {    /* wait for command complete */
            }
        } while (CdControlB(0x15, (s32)gCdPosBuffer, 0) == 0 || CdControlB(9, 0, 0) == 0);    /* CdlSeekL, CdlPause */
        return 1;
    }
    goto check;
}
