extern s32 D_800AD238;
extern u8 cdStatus;
extern u8 cdStatusDetail;
extern s32 cdMode;
extern s32 cdPhase;
extern u8 D_800AD265;
extern s32 cdWaitTimer;
extern s32 (*volatile cdCommandCallback)(s32 arg0, u8 *arg1);

void func_8008BA60(s32 arg0, u8 *arg1) {
    s32 temp_a2;

    temp_a2 = arg0 & 0xFF;
    if (temp_a2 == 2) {
        if (cdStatus == 0xE) {
            if ((D_800AD265 ^ cdStatusDetail) & 0x80) {
                cdPhase = 0xF;
                cdMode = temp_a2;
                cdWaitTimer = 3;
            }
            D_800AD265 = cdStatusDetail;
        }
    }
    if ((arg0 & 0xFF) == 5) {
        if (*arg1 & 0x10) {
            cdMode = 2;
            cdPhase = 0xC;
            if ((cdCommandCallback != NULL) && (D_800AD238 != 0)) {
                cdCommandCallback(5, arg1);
            }
        } else {
            cdMode = 1;
            cdPhase = 0xB;
        }
    }
}
