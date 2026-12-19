/* identical to func_80081164 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800D4C08;
extern s32 D_800D4C0C;
void func_800806BC(s32 *arg0);
void func_800811D0(s32 arg0, s32 arg1);

s16 func_8008111C(s16 arg0) {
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
        D_800D4C08 = 1;
        if (var_a1 != 0) {
            var_v0 = (var_v1 | 0x100) << 0x10;
        } else {
            var_v0 = var_v1 << 0x10;
        }
        D_800D4C0C = var_v0 >> 0x10;
        tmp = var_v1;
        if (tmp == 0) {
            func_800811D0(0, var_a1);
        }
        func_800806BC(&D_800D4C08);
        return tmp;
    }
    return -1;
}
