extern s32 D_800AD238;
extern u8 cdStatus;
extern s32 cdMode;
extern s32 cdPhase;
extern s32 D_800AD280[];
extern s32 (*volatile D_800C3F10)(s32 arg0, u8 *arg1);
void func_8008BC3C(u8 *arg0);

void func_8008BB70(s32 arg0, u8 *arg1) {
    u8 *var_s0;
    s32 va0;

    var_s0 = arg1;
    va0 = arg0;
    if ((D_800AD280[cdStatus] != 0) || ((va0 & 0xFF) == 5)) {
        func_8008BC3C(var_s0);
    }
    if (*var_s0 & 0x10) {
        cdMode = 2;
        cdPhase = 0xC;
    }
    if ((D_800C3F10 != NULL) && (D_800AD238 != 0)) {
        D_800C3F10(va0 & 0xFF, var_s0);
    }
}
