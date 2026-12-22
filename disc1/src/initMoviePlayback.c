extern s32 dsCQGetResult(s32, s32);
extern u8 *framesToTimecode(s32 arg0, u8 *arg1);
extern s32 sendCdCommand(s32 arg0, s32 arg1, s32 arg2);
extern u16 gCdPosLo;
extern u8 gCdFilePosHi;
extern u8 gCdSeekPos[];
extern u8 *gMovieResultPtr;

/**
 * Configures the CD drive for movie playback: selects the CD mode (0x90, or 0xA8 when arg0 is
 * non-zero), polls the drive status, then formats the current CD position and issues seek and pause
 * commands. Returns 1 once seek and pause are queued, or 0 when the status poll times out.
 */
s32 initMoviePlayback(s32 arg0) {
    u8 cdModeParam;
    s32 retryCount;
    u8 cdCommandStatusCode;
    s32 cdMode;

    retryCount = 0;
    if (arg0 != 0) goto a8;
    cdMode = 0x90;
    goto store;
ret0:
    return 0;
a8:
    cdMode = 0xA8;
store:
    cdModeParam = cdMode;
    goto main;

wait10:
    vsyncService(5);
    sendCdCommand(1, 0, (s32)gMovieResultPtr);
    retryCount++;
    cdCommandStatusCode = *gMovieResultPtr;
    if (!(retryCount < 0x25U)) {
        goto ret0;
    }
check:
    if (cdCommandStatusCode & 0x10) goto wait10;
    if (cdCommandStatusCode & 2) {
        retryCount = 0;
        goto main;
    }
    retryCount = 0;
wait2:
    vsyncService(5);
    sendCdCommand(1, 0, (s32)gMovieResultPtr);
    retryCount++;
    cdCommandStatusCode = *gMovieResultPtr;
    if (!(retryCount < 0x25U)) {
        goto ret0;
    }
    if (!(cdCommandStatusCode & 2)) goto wait2;
    goto main;

main:
    sendCdCommand(0xE, (s32)&cdModeParam, (s32)gMovieResultPtr);
    cdCommandStatusCode = *gMovieResultPtr;
    if (!(cdCommandStatusCode & 0x15)) {
        vsyncService(3);
        framesToTimecode((gCdFilePosHi << 16) | gCdPosLo, gCdSeekPos);
        retryCount = 2;
        do {
            while (dsCQGetResult(1, 0) != retryCount) {
            }
        } while (sendCdCommand(0x15, (s32)gCdSeekPos, 0) == 0 || sendCdCommand(9, 0, 0) == 0);
        return 1;
    }
    goto check;
}
