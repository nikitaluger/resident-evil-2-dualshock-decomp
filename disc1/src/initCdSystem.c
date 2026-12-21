extern void cdInit(void);
extern void initCdAudio(void);
extern void resetCdDriveState(void);
extern void setDsReadMode(u32);
extern void VSyncCallback(s32, void (*)(void));
extern void cdCommandHandler(void);
extern void cdReadyHandler(void);
extern void updateCdControlState(void);
extern s32 gCdSystemEnabled;
extern s32 gCdReadyCallbackEnabled;
extern volatile s32 gCdIssueCallback;
extern volatile s32 cdCommandCallback;
extern volatile s32 gCdEventHandler;
extern void (*gCdCallbackSync)(void);
extern void (*gCdCallbackReady)(void);

/**
 * Initializes the CD subsystem: starts the CD driver and audio, clears the command/event callbacks,
 * resets the drive, and installs the sync, ready and control callbacks. Finally marks the CD system
 * (and its ready callback) as enabled.
 */
void initCdSystem(void) {
    cdInit();
    initCdAudio();
    gCdEventHandler = 0;
    cdCommandCallback = gCdEventHandler;
    gCdIssueCallback = 0;
    resetCdDriveState();
    setDsReadMode(0);
    gCdCallbackSync = cdCommandHandler;
    gCdCallbackReady = cdReadyHandler;
    VSyncCallback(0, updateCdControlState);
    gCdSystemEnabled = 1;
    gCdReadyCallbackEnabled = 1;
}
