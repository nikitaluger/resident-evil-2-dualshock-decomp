/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s8 Vab_id;
extern s8 gArmsVabId;
extern s8 gRoomVabId;
extern s8 gEnemyVabId;
extern s8 gVabId;
extern s8 gMainBgmVabId;
extern s8 gSndVabId;
extern s32 gSerialVolumeL;
extern s16 gIboxCursorColor;
extern char gSpuVoiceTable[];
extern s32 gReverbDepthL;
extern s16 D_800D783C;
extern s32 gSpuReverbDepth;
extern s8 gBgmFadeActive;
extern s32 pEdt_adr;
extern s32 D_800DBB7C;
extern s32 gRoomVabHeadPtrAlt;
extern s32 pEdt_adr_enemy;
extern s32 gRoomVabHeadPtr;
extern s32 gMasterVolumeL;
extern s8 gBgmFadeFrames;
extern s32 Snd_cd_on;

/**
 * Resets the sound system state before it is re-initialised: stops CD sound,
 * clears the VAB ids and the sound flags, installs the default stereo volume
 * values (0x7F007F max, 0x400040 mid) and zeroes the 0x300-byte SPU/sequence
 * work buffer at gSpuVoiceTable plus the 24 halfwords below gIboxCursorColor. Finally it
 * points the two sequence-edit areas at their heap buffers.
 */
void initSoundWork(void) {
    s32 maxVolume, halfVolume;
    char *work;
    char *volume;
    char *clear0;
    char *clear1;
    char *clear2;
    char *clear3;
    char *clear4;
    char *clear5;
    char *clear6;
    char *clear7;
    s32 count;

    maxVolume = 0x7F007F;
    halfVolume = 0x400040;
    count = 0x18;
    work = gSpuVoiceTable;
    clear7 = work + 0x31C;
    clear6 = work + 0x318;
    clear5 = work + 0x314;
    clear4 = work + 0x310;
    clear3 = work + 0x30C;
    clear2 = work + 0x308;
    clear1 = work + 0x304;
    clear0 = work + 0x300;
    volume = (char *)&gIboxCursorColor;
    {
        gBgmFadeActive = 0;
        gBgmFadeFrames = 0;
        D_800D783C = 0;
        Snd_cd_on = 0;
        gMasterVolumeL = maxVolume;
        gReverbDepthL = halfVolume;
    }
    gSpuReverbDepth = halfVolume;
    gSerialVolumeL = maxVolume;
    gEnemyVabId = -1;
    gRoomVabId = -1;
    gArmsVabId = -1;
    Vab_id = -1;
    gSndVabId = -1;
    gMainBgmVabId = -1;
    gVabId = -1;
    do {
        clear7 -= 0x20;
        clear6 -= 0x20;
        clear5 -= 0x20;
        clear4 -= 0x20;
        clear3 -= 0x20;
        clear2 -= 0x20;
        clear1 -= 0x20;
        clear0 -= 0x20;
        volume -= 2;
        count -= 1;
        *(s16 *)volume = 0;
        *(s32 *)clear0 = 0;
        *(s32 *)clear1 = 0;
        *(s32 *)clear2 = 0;
        *(s32 *)clear3 = 0;
        *(s32 *)clear4 = 0;
        *(s32 *)clear5 = 0;
        *(s32 *)clear6 = 0;
        *(s32 *)clear7 = 0;
    } while (count != 0);
    pEdt_adr = 0x801FB700;
    D_800DBB7C = 0x801FAA00;
    gRoomVabHeadPtr = 0;
    pEdt_adr_enemy = 0;
    gRoomVabHeadPtrAlt = 0;
}
