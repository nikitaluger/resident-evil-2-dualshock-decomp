/* identical to initSystem in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void func_8002AEC8();
void initGlobal();
void resetCallback();
void func_80095384();
void func_80095C5C();
s32 initCdSystem();
s32 initMojiDisplay();
s32 initTaskSystem();
s32 func_80031F88();
s32 func_8007836C();
s32 func_8008D224();
s32 initDrawEnv();
s32 func_8008F768();
s32 resetGraph();
s32 func_80090130();
s32 setDrawMode();
s32 func_80095320();
s32 func_80095330();
s32 padInitDirect();
extern char gGpuWork[];
extern s8 gDrawBufferId;
extern s8 D_800CE599;
extern s32 gSysFlag;
extern char dispEnvTable[];
extern s8 D_800DFAAE;
extern s8 D_800DFAAF;
extern s8 D_800DFB46;
extern s8 D_800DFB47;
extern s32 D_800DFD04;
extern s32 D_800DFD08;
extern s8 D_800DFD0E;
extern s8 D_800E8720;
extern s8 gBgmVolume;
extern s32 func_8002B6AC[];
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
    func_80090130(0);
    func_8008D224();
    initCdSystem();
    initDrawEnv(dispEnvTable, 0, 0, 0x140, 0xF0);
    initDrawEnv(dispEnvTable + 0x98, 0, 0xF0, 0x140, 0xF0);
    func_8008F768(dispEnvTable + 0x5C, 0, 0xF0, 0x140, 0xF0);
    func_8008F768(dispEnvTable + 0xF4, 0, 0, 0x140, 0xF0);
    D_800DFB47 = 1;
    D_800DFAAF = 1;
    D_800DFB46 = 0;
    D_800DFAAE = 0;
    func_80095330(0);
    func_80095384();
    func_80095320();
    gameWork = gGpuWork;
    padInitDirect(gameWork + 0x20CC, gameWork + 0x20F0);
    func_80095C5C();
    setDrawMode(dispEnvTable + 0x70, 0, 0, 0xC0, 0);
    setDrawMode(dispEnvTable + 0x108, 0, 0, 0xC0, 0);
    setDrawMode(dispEnvTable + 0x7C, 0, 0, 0x80, 0);
    setDrawMode(dispEnvTable + 0x114, 0, 0, 0x80, 0);
    initGlobal();
    gDrawBufferId = 0;
    D_800E8720 = 0x64;
    gBgmVolume = 0x64;
    D_800CE599 = 0;
    D_800DFD0E = 0;
    D_800DFD04 = 0;
    D_800DFD08 = 0xF00140;
    initMojiDisplay();
    func_8007836C();
    func_8002AEC8();
    func_80031F88(0, &screenTransitionTask);
    func_80031F88(1, &func_8002B6AC[0]);
    func_80031F88(2, &func_8002B6AC[0]);
    resetGraph(0);
}
