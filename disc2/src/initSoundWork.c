/* identical to func_80059654 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s8 gVabId;
extern s8 gVabSlotId;
extern s8 gRoomSoundBank;
extern s8 gRoomEnemyVabSlot;
extern s8 gCoreSeVabId;
extern s8 D_800D4C05;
extern s8 D_800D4C06;
extern s32 gSpuCommonVolL;
extern s16 g_itemBoxHighlightPulse;
extern char gSeRequest[];
extern s32 gSpuStereoVolL;
extern s16 D_800D77F4;
extern s32 gSndReverbMixL;
extern s8 gBgmFadeState;
extern s32 gEdtTable;
extern s32 D_800DBB34;
extern s32 gRoomSoundId2;
extern s32 D_800DBB3C;
extern s32 gRoomSoundId;
extern s32 gMainSpuVol;
extern s8 gBgmFadeTimer;
extern s32 gSndCdOn;

/** Initializes the sound subsystem: clears BGM fade state/timer, SPU/CD volumes,
 * VAB/slot IDs, zeroes every SE request buffer entry, and sets the EDT/sound
 * work table pointers to their defaults. */
void initSoundWork(void) {
    s32 kMainVol;
    s32 kCdVol;
    char *seReq;
    char *req0x31C;
    char *req0x318;
    char *req0x314;
    char *req0x310;
    char *req0x30C;
    char *req0x308;
    char *req0x304;
    char *req0x300;
    char *sndWork;
    char *req0x308a;
    char *req0x30Ca;
    char *req0x310a;
    char *req0x314a;
    char *req0x318a;
    char *req0x31Ca;
    s32 entryCount;

    kMainVol = 0x7F007F;
    kCdVol = 0x400040;
    entryCount = 0x18;
    seReq = gSeRequest;
    req0x31C = seReq + 0x31C;
    req0x318 = seReq + 0x318;
    req0x314 = seReq + 0x314;
    req0x310 = seReq + 0x310;
    req0x30C = seReq + 0x30C;
    req0x308 = seReq + 0x308;
    req0x304 = seReq + 0x304;
    req0x300 = seReq + 0x300;
    sndWork = &g_itemBoxHighlightPulse;
    {
    gBgmFadeState = 0;
    gBgmFadeTimer = 0;
    D_800D77F4 = 0;
    gSndCdOn = 0;
    gMainSpuVol = kMainVol;
    gSpuStereoVolL = kCdVol;
    }
    gSndReverbMixL = kCdVol;
    gSpuCommonVolL = kMainVol;
    gRoomEnemyVabSlot = -1;
    gRoomSoundBank = -1;
    gVabSlotId = -1;
    gVabId = -1;
    D_800D4C06 = -1;
    D_800D4C05 = -1;
    gCoreSeVabId = -1;
    do {
        req0x31C -= 0x20;
        req0x318 -= 0x20;
        req0x314 -= 0x20;
        req0x310 -= 0x20;
        req0x30C -= 0x20;
        req0x308 -= 0x20;
        req0x304 -= 0x20;
        req0x300 -= 0x20;
        sndWork -= 2;
        entryCount -= 1;
        *(s16 *)sndWork = 0;
        *(s32 *)req0x300 = 0;
        *(s32 *)req0x304 = 0;
        *(s32 *)req0x308 = 0;
        *(s32 *)req0x30C = 0;
        *(s32 *)req0x310 = 0;
        *(s32 *)req0x314 = 0;
        *(s32 *)req0x318 = 0;
        *(s32 *)req0x31C = 0;
    } while (entryCount != 0);
    gEdtTable = 0x801FB700;
    D_800DBB34 = 0x801FAA00;
    gRoomSoundId = 0;
    D_800DBB3C = 0;
    gRoomSoundId2 = 0;
}
