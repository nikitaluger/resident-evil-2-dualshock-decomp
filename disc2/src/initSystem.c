/* identical to initSystem in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void initMainWork();
void initGlobal();
void resetCallback();
void padStartCom();
void callResetPadState();
s32 initCdSystem();
s32 initMojiDisplay();
s32 initTaskSystem();
s32 startTaskSlot();
s32 func_8007836C();
s32 initGteRegisters();
s32 initDrawEnv();
s32 initDispEnv();
s32 resetGraph();
s32 setGraphDebug();
s32 setDrawMode();
s32 func_80095320();
s32 padInit();
s32 padInitDirect();
extern char gGpuWork[];
extern s8 gDrawBufferId;
extern s8 sCdVolumeHalfFlag;
extern s32 gSysFlag;
extern char dispEnvTable[];
extern s8 D_800DFAAE;
extern s8 D_800DFAAF;
extern s8 D_800DFB46;
extern s8 D_800DFB47;
extern s32 D_800DFD04;
extern s32 D_800DFD08;
extern s8 gKeyConfigIndex;
extern s8 gSeVolume;
extern s8 gBgmVolume;
extern s32 initGteTask[];
extern s32 screenTransitionTask;

/**
 * One-time initialization of the game system before the main loop: resets the callbacks, sets up the
 * display environments and draw modes, clears the global work area, starts the pad, CD and sound
 * drivers and registers the main, sub and auxiliary tasks. Called once from gameMainLoop.
 */
void initSystem(void) {
    s32 pad[6];
    char *gameWork;
    initTaskSystem();
    gSysFlag |= 0x40;
    resetCallback();
    setGraphDebug(0);
    initGteRegisters();
    initCdSystem();
    initDrawEnv(dispEnvTable, 0, 0, 0x140, 0xF0);
    initDrawEnv(dispEnvTable + 0x98, 0, 0xF0, 0x140, 0xF0);
    initDispEnv(dispEnvTable + 0x5C, 0, 0xF0, 0x140, 0xF0);
    initDispEnv(dispEnvTable + 0xF4, 0, 0, 0x140, 0xF0);
    D_800DFB47 = 1;
    D_800DFAAF = 1;
    D_800DFB46 = 0;
    D_800DFAAE = 0;
    padInit(0);
    padStartCom();
    func_80095320();
    gameWork = gGpuWork;
    padInitDirect(gameWork + 0x20CC, gameWork + 0x20F0);
    callResetPadState();
    setDrawMode(dispEnvTable + 0x70, 0, 0, 0xC0, 0);
    setDrawMode(dispEnvTable + 0x108, 0, 0, 0xC0, 0);
    setDrawMode(dispEnvTable + 0x7C, 0, 0, 0x80, 0);
    setDrawMode(dispEnvTable + 0x114, 0, 0, 0x80, 0);
    initGlobal();
    gDrawBufferId = 0;
    gSeVolume = 0x64;
    gBgmVolume = 0x64;
    sCdVolumeHalfFlag = 0;
    gKeyConfigIndex = 0;
    D_800DFD04 = 0;
    D_800DFD08 = 0xF00140;
    initMojiDisplay();
    func_8007836C();
    initMainWork();
    startTaskSlot(0, &screenTransitionTask);
    startTaskSlot(1, &initGteTask[0]);
    startTaskSlot(2, &initGteTask[0]);
    resetGraph(0);
}
