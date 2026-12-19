s32 func_8008BEDC(s32 arg0, s32 arg1);
s32 func_8008BEFC(s32 arg0, s32 arg1);
void func_8008C6B4(void);
extern s32 D_800AD304;
extern s32 D_800AD308;
extern s32 D_800AD30C;
extern s32 D_800AD310;
extern s32 D_800AD314;
extern s32 D_800AD31C;
extern s32 D_800AD320;
extern s32 (*D_800AD328)(s32 arg0, s32 arg1);
void func_8008C374(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 tick;
    var_s0 = arg0;
    D_800AD320 = func_80085EA0(-1);
    if (D_800AD310 & 1) {
        if (D_800AD30C > 0) {
            func_8008BEFC(D_800AD308, D_800AD304);
            D_800AD314 = arg1;
            return;
        }
        func_8008C6B4();
        if (D_800AD328 != NULL) {
            if (D_800AD30C < 0) {
                var_s0 = 5;
            }
            D_800AD328(var_s0 & 0xFF, arg1);
        }
    } else {
        if (D_800AD30C > 0) {
            func_8008BEDC(D_800AD308, D_800AD304);
            D_800AD308 += D_800AD304 * 4;
            D_800AD30C -= 1;
        }
        tick = func_80085EA0(-1);
        if ((D_800AD31C + 0x4B0) < tick) {
            D_800AD30C = -1;
        }
        if ((D_800AD30C == 0) || ((tick = func_80085EA0(-1)), (D_800AD31C + 0x4B0) < tick)) {
            func_8008C6B4();
            if (D_800AD328 != NULL) {
                var_s0 = 2;
                if (D_800AD30C < 0) {
                    var_s0 = 5;
                }
                D_800AD328(var_s0 & 0xFF, arg1);
            }
        }
    }
}
