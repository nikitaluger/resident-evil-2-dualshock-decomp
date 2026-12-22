/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void spuInitTransferBuffer();
void ResetCallback();
s32 spuInitHardware();
s32 spuWriteReg();
extern s32 spuTransferLock;
extern s32 gSpuKeyOnMirror;
extern s32 gSpuTransferMode;
extern s32 gSpuReverbEnabled;
extern s32 gSpuReverbState;
extern s32 revWorkAreaStart;
extern s32 gSpuReverbStateCache;
extern s16 gReverbVolLeft;
extern s16 gReverbVolRight;
extern s32 gSpuReverbWorkAreaCache;
extern s32 gSpuReverbFeedback;
extern s32 gSpuKeyOnDeferred;
extern s32 gSpuKeyPendingFlag;
extern s16 D_800AB2E2;
extern s32 gSpuKeyMode;
extern s32 gSpuMemCount;
extern s32 gSpuAllocLastNum;
extern s32 gSpuMemList;
extern s32 revWorkAreaStartTbl;

/**
 * Resets the SPU: runs the sound callback, reinitializes the SPU hardware in the given mode, clears
 * the 24-entry voice register mirror when mode is 0, reinitializes the sound driver, then clears the
 * reverb work area/program and the transfer lock, key-on mirror and pending-key state.
 */
void spuReset(s32 mode) {
    char *voiceReg;
    s32 voiceCount;
    u16 volume;

    ResetCallback();
    spuInitHardware(mode);
    volume = 0xC000;
    if (mode == 0) {
        voiceCount = 0x17;
        voiceReg = &D_800AB2E2;
        do {
            *(u16 *)voiceReg = volume;
            voiceReg -= 2;
        } while (--voiceCount >= 0);
    }
    spuInitTransferBuffer();
    gSpuReverbEnabled = 0;
    gSpuReverbState = 0;
    gSpuReverbStateCache = 0;
    gReverbVolLeft = 0;
    gReverbVolRight = 0;
    gSpuReverbWorkAreaCache = 0;
    revWorkAreaStart = revWorkAreaStartTbl;
    gSpuReverbFeedback = 0;
    spuWriteReg(0xD1, revWorkAreaStartTbl, 0);
    gSpuMemCount = 0;
    gSpuAllocLastNum = 0;
    gSpuMemList = 0;
    gSpuTransferMode = 0;
    spuTransferLock = 0;
    gSpuKeyOnMirror = 0;
    gSpuKeyPendingFlag = 0;
    gSpuKeyOnDeferred = 0;
    gSpuKeyMode = 0;
}
