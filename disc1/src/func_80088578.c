extern s32 gCdCallbackSync;
extern s32 gCdCallbackReady;
extern s32 gCdStatus;
extern s32 gCdStatusCode2;

void func_80086084(void);
void func_800860B4();
void func_80088B20(void);

void func_80088578(void) {
    gCdCallbackReady = 0;
    gCdCallbackSync = 0;
    gCdStatusCode2 = 0;
    gCdStatus = 0;
    func_80086084();
    func_800860B4(2, func_80088B20);
}
