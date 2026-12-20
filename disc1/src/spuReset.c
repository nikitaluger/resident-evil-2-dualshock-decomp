/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void func_800792EC();
void func_80086084();
s32 spuInitHardware();
s32 func_80078FAC();
extern s32 spuTransferLock;
extern s32 gSpuKeyOnMirror;
extern s32 D_800AB288;
extern s32 D_800AB28C;
extern s32 D_800AB290;
extern s32 revWorkAreaStart;
extern s32 D_800AB29C;
extern s16 D_800AB2A0;
extern s16 D_800AB2A2;
extern s32 D_800AB2A4;
extern s32 D_800AB2A8;
extern s32 gSpuKeyOnDeferred;
extern s32 gSpuKeyPendingFlag;
extern s16 D_800AB2E2;
extern s32 gSpuKeyMode;
extern s32 D_800AB6EC;
extern s32 D_800AB6F0;
extern s32 D_800AB6F4;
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

    func_80086084();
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
    func_800792EC();
    D_800AB28C = 0;
    D_800AB290 = 0;
    D_800AB29C = 0;
    D_800AB2A0 = 0;
    D_800AB2A2 = 0;
    D_800AB2A4 = 0;
    revWorkAreaStart = revWorkAreaStartTbl;
    D_800AB2A8 = 0;
    func_80078FAC(0xD1, revWorkAreaStartTbl, 0);
    D_800AB6EC = 0;
    D_800AB6F0 = 0;
    D_800AB6F4 = 0;
    D_800AB288 = 0;
    spuTransferLock = 0;
    gSpuKeyOnMirror = 0;
    gSpuKeyPendingFlag = 0;
    gSpuKeyOnDeferred = 0;
    gSpuKeyMode = 0;
}
