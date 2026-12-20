extern void cdInit(void);
extern void initCdAudio(void);
extern void resetCdDriveState(void);
extern void func_8008C730(u32);
extern void func_80086148(s32, void (*)(void));
extern void cdCommandHandler(void);
extern void func_8008BB70(void);
extern void updateCdControlState(void);
extern s32 D_800ACE10;
extern s32 D_800AD238;
extern volatile s32 gCdIssueCallback;
extern volatile s32 cdCommandCallback;
extern volatile s32 gCdEventHandler;
extern void (*gCdCallbackSync)(void);
extern void (*gCdCallbackReady)(void);

void initCdSystem(void) {
    cdInit();
    initCdAudio();
    gCdEventHandler = 0;
    cdCommandCallback = gCdEventHandler;
    gCdIssueCallback = 0;
    resetCdDriveState();
    func_8008C730(0);
    gCdCallbackSync = cdCommandHandler;
    gCdCallbackReady = func_8008BB70;
    func_80086148(0, updateCdControlState);
    D_800ACE10 = 1;
    D_800AD238 = 1;
}
