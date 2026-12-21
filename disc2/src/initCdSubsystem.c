/* identical to func_8008AE68 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void cdInit(void);
extern void cdAudioInit(void);
extern void cdResetDriverState(void);
extern void func_8008C6E8(u32);
extern void func_80086100(s32, void (*)(void));
extern void cdSyncIntrHandler(void);
extern void cdProcessReadyIntr(void);
extern void updateCdCommandHandler(void);
extern s32 D_800ACDCC;
extern s32 D_800AD1F4;
extern volatile s32 g_cdVsyncCallbacks;
extern volatile s32 g_cdResultCallback;
extern volatile s32 g_cdReadyCallbacks;
extern void (*g_cdSyncCallback)(void);
extern void (*g_cdReadyCallback)(void);

/**
 * Initializes the CD subsystem: resets driver/audio state, clears callback counters,
 * installs the sync/ready interrupt handlers and command handler, and marks the CD driver ready.
 */
void initCdSubsystem(void) {
    cdInit();
    cdAudioInit();
    g_cdReadyCallbacks = 0;
    g_cdResultCallback = g_cdReadyCallbacks;
    g_cdVsyncCallbacks = 0;
    cdResetDriverState();
    func_8008C6E8(0);
    g_cdSyncCallback = cdSyncIntrHandler;
    g_cdReadyCallback = cdProcessReadyIntr;
    func_80086100(0, updateCdCommandHandler);
    D_800ACDCC = 1;
    D_800AD1F4 = 1;
}
