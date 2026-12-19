/* identical to func_8008C374 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80085E58(s32 arg0);
s32 func_8008BE94(s32 arg0, s32 arg1);
s32 func_8008BEB4(s32 arg0, s32 arg1);
void func_8008C66C(void);
extern s32 D_800AD2C0;
extern s32 D_800AD2C4;
extern s32 D_800AD2C8;
extern s32 D_800AD2CC;
extern s32 D_800AD2D0;
extern s32 D_800AD2D8;
extern s32 D_800AD2DC;
extern s32 (*D_800AD2E4)(s32 arg0, s32 arg1);
void func_8008C32C(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 tick;
    var_s0 = arg0;
    D_800AD2DC = func_80085E58(-1);
    if (D_800AD2CC & 1) {
        if (D_800AD2C8 > 0) {
            func_8008BEB4(D_800AD2C4, D_800AD2C0);
            D_800AD2D0 = arg1;
            return;
        }
        func_8008C66C();
        if (D_800AD2E4 != NULL) {
            if (D_800AD2C8 < 0) {
                var_s0 = 5;
            }
            D_800AD2E4(var_s0 & 0xFF, arg1);
        }
    } else {
        if (D_800AD2C8 > 0) {
            func_8008BE94(D_800AD2C4, D_800AD2C0);
            D_800AD2C4 += D_800AD2C0 * 4;
            D_800AD2C8 -= 1;
        }
        tick = func_80085E58(-1);
        if ((D_800AD2D8 + 0x4B0) < tick) {
            D_800AD2C8 = -1;
        }
        if ((D_800AD2C8 == 0) || ((tick = func_80085E58(-1)), (D_800AD2D8 + 0x4B0) < tick)) {
            func_8008C66C();
            if (D_800AD2E4 != NULL) {
                var_s0 = 2;
                if (D_800AD2C8 < 0) {
                    var_s0 = 5;
                }
                D_800AD2E4(var_s0 & 0xFF, arg1);
            }
        }
    }
}
