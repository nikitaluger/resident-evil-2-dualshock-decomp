extern s32 D_800D4C50;
extern s32 D_800D4C54;
void spuSetReverbModeParam(s32 *arg0);
void func_80081218(s32 arg0, s32 arg1);

s16 func_80081164(s16 arg0) {
    s16 var_v1;
    s32 var_a1;
    s32 var_v0;
    s16 tmp;

    var_a1 = 0;
    var_v1 = arg0;
    if ((s16)arg0 < 0) {
        var_a1 = 1;
        var_v1 = -arg0;
    }
    if ((u16)var_v1 < 0xAU) {
        D_800D4C50 = 1;
        if (var_a1 != 0) {
            var_v0 = (var_v1 | 0x100) << 0x10;
        } else {
            var_v0 = var_v1 << 0x10;
        }
        D_800D4C54 = var_v0 >> 0x10;
        tmp = var_v1;
        if (tmp == 0) {
            func_80081218(0, var_a1);
        }
        spuSetReverbModeParam(&D_800D4C50);
        return tmp;
    }
    return -1;
}
