/* identical to func_800791F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void initSpuDmaTransfer();
void resetCallback();
s32 spuInit();
s32 spuSetReverbReg();
extern s32 g_spuDmaDirect;
extern s32 g_spuKonState;
extern s32 g_spuTransferMode;
extern s32 gSpuReverbEnabled;
extern s32 gSpuReverbReserveWa;
extern s32 gSpuReverbOffsetAddr;
extern s32 D_800AB258;
extern s16 gSpuVolumeLeft;
extern s16 gSpuVolumeRight;
extern s32 D_800AB260;
extern s32 D_800AB264;
extern s32 g_spuKeyQueue;
extern s32 spuRegisterQueueMask;
extern s16 D_800AB29E;
extern s32 spuEnv;
extern s32 g_spuMemListBlocks;
extern s32 g_spuAllocLastNum;
extern s32 sSpuMemList;
extern s32 g_spuReverbWorkAreaSizes;

/**
 * Resets the SPU driver: stops callbacks, reinitialises the SPU, and on a full reset (mode 0) restores
 * the 24 voice volume words to 0xC000. Then clears the driver's shadow state (key and register queues,
 * reverb offset, allocation list) and programs the reverb work area.
 */
void spuReset(s32 mode) {
    char *volPtr;
    s32 count;
    u16 volume;

    resetCallback();
    spuInit(mode);
    volume = 0xC000;
    if (mode == 0) {
        count = 0x17;
        volPtr = &D_800AB29E;
        do {
            *(u16 *)volPtr = volume;
            volPtr -= 2;
        } while (--count >= 0);
    }
    initSpuDmaTransfer();
    gSpuReverbEnabled = 0;
    gSpuReverbReserveWa = 0;
    D_800AB258 = 0;
    gSpuVolumeLeft = 0;
    gSpuVolumeRight = 0;
    D_800AB260 = 0;
    gSpuReverbOffsetAddr = g_spuReverbWorkAreaSizes;
    D_800AB264 = 0;
    spuSetReverbReg(0xD1, g_spuReverbWorkAreaSizes, 0);
    g_spuMemListBlocks = 0;
    g_spuAllocLastNum = 0;
    sSpuMemList = 0;
    g_spuTransferMode = 0;
    g_spuDmaDirect = 0;
    g_spuKonState = 0;
    spuRegisterQueueMask = 0;
    g_spuKeyQueue = 0;
    spuEnv = 0;
}
