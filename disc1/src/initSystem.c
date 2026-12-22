/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void initSystemWorkState();
void resetGameWork();
void ResetCallback();
void padStartCom();
void padInitVsyncIrqWrapper();
s32 initCdWork();
s32 initMojiDisplay();
s32 initCdAsyncSlots();
s32 setCdAsyncSlotEntry();
s32 initFt4PrimPool();
s32 enableCdInterrupt();
s32 setDefDrawEnv();
s32 setDispEnv();
s32 resetGraph();
s32 setGraphDebug();
s32 initDrawModePrim();
s32 func_80095368();
s32 padInit();
s32 padInitDirect();
extern char gGame[];
extern s8 gCbufId;
extern s8 gSoundOutputMode;
extern s32 gSystemFlg;
extern char gBgWork[];
extern s8 D_800DFAF6;
extern s8 D_800DFAF7;
extern s8 D_800DFB8E;
extern s8 D_800DFB8F;
extern s32 gBgDrawRectX;
extern s32 D_800DFD50;
extern s8 gKeyConfigPending;
extern s8 Volume_Se;
extern s8 gVolumeBgm;
extern s32 cdAsyncSlotInit[];
extern s32 initTexDisplayResources;

/**
 * One-time boot initialisation (Init_system in the main loop): resets the GPU/CD callbacks, sets up
 * the display and drawing environments and ordering tables, initialises the global work area, and
 * registers the main, sub and aux task entry points.
 */
void initSystem(void) {
    s32 pad[6];
    char *pGame;
    initCdAsyncSlots();
    gSystemFlg |= 0x40;
    ResetCallback();
    setGraphDebug(0);
    enableCdInterrupt();
    initCdWork();
    setDefDrawEnv(gBgWork, 0, 0, 0x140, 0xF0);
    setDefDrawEnv(gBgWork + 0x98, 0, 0xF0, 0x140, 0xF0);
    setDispEnv(gBgWork + 0x5C, 0, 0xF0, 0x140, 0xF0);
    setDispEnv(gBgWork + 0xF4, 0, 0, 0x140, 0xF0);
    D_800DFB8F = 1;
    D_800DFAF7 = 1;
    D_800DFB8E = 0;
    D_800DFAF6 = 0;
    padInit(0);
    padStartCom();
    func_80095368();
    pGame = gGame;
    padInitDirect(pGame + 0x20CC, pGame + 0x20F0);
    padInitVsyncIrqWrapper();
    initDrawModePrim(gBgWork + 0x70, 0, 0, 0xC0, 0);
    initDrawModePrim(gBgWork + 0x108, 0, 0, 0xC0, 0);
    initDrawModePrim(gBgWork + 0x7C, 0, 0, 0x80, 0);
    initDrawModePrim(gBgWork + 0x114, 0, 0, 0x80, 0);
    resetGameWork();
    gCbufId = 0;
    Volume_Se = 0x64;
    gVolumeBgm = 0x64;
    gSoundOutputMode = 0;
    gKeyConfigPending = 0;
    gBgDrawRectX = 0;
    D_800DFD50 = 0xF00140;
    initMojiDisplay();
    initFt4PrimPool();
    initSystemWorkState();
    setCdAsyncSlotEntry(0, &initTexDisplayResources);
    setCdAsyncSlotEntry(1, &cdAsyncSlotInit[0]);
    setCdAsyncSlotEntry(2, &cdAsyncSlotInit[0]);
    resetGraph(0);
}
