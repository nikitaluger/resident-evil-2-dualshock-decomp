extern void cdInit(void);
extern void func_80088484(void);
extern void func_8008AF04(void);
extern void func_8008C730(u32);
extern void func_80086148(s32, void (*)(void));
extern void func_8008B5EC(void);
extern void func_8008BB70(void);
extern void updateCdControlState(void);
extern s32 D_800ACE10;
extern s32 D_800AD238;
extern volatile s32 D_800C3F08;
extern volatile s32 cdCommandCallback;
extern volatile s32 D_800C3F10;
extern void (*gCdCallbackSync)(void);
extern void (*gCdCallbackReady)(void);

void func_8008AE68(void) {
    cdInit();
    func_80088484();
    D_800C3F10 = 0;
    cdCommandCallback = D_800C3F10;
    D_800C3F08 = 0;
    func_8008AF04();
    func_8008C730(0);
    gCdCallbackSync = func_8008B5EC;
    gCdCallbackReady = func_8008BB70;
    func_80086148(0, updateCdControlState);
    D_800ACE10 = 1;
    D_800AD238 = 1;
}
