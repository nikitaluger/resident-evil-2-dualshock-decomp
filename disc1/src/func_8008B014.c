void cdReset(void);
void func_80086148(s32, s32);
extern s32 D_800AD238;
extern s32 gCdCallbackSync;
extern s32 gCdCallbackReady;

void func_8008B014(void) {
    D_800AD238 = 0;
    cdReset();
    gCdCallbackSync = 0;
    gCdCallbackReady = 0;
    func_80086148(0, 0);
}
