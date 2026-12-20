extern s32 D_800AD238;
extern u8 cdStatus;
extern s32 cdMode;
extern s32 cdPhase;
extern s32 gCdCommandPending[];
extern s32 (*volatile gCdEventHandler)(s32 arg0, u8 *arg1);
void cdDecodeStatus(u8 *arg0);

void func_8008BB70(s32 arg0, u8 *arg1) {
    u8 *var_s0;
    s32 va0;

    var_s0 = arg1;
    va0 = arg0;
    if ((gCdCommandPending[cdStatus] != 0) || ((va0 & 0xFF) == 5)) {
        cdDecodeStatus(var_s0);
    }
    if (*var_s0 & 0x10) {
        cdMode = 2;
        cdPhase = 0xC;
    }
    if ((gCdEventHandler != NULL) && (D_800AD238 != 0)) {
        gCdEventHandler(va0 & 0xFF, var_s0);
    }
}
