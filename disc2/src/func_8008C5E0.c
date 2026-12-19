/* identical to func_8008C628 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80085E58(s32 arg0);
s32 func_8008AA7C(s32 arg0);
void func_8008C66C(void);
extern s32 D_800AD2C8;
extern s32 D_800AD2D8;

s32 func_8008C5E0(s32 arg0) {
    s32 var_s0;
    s32 vsync;

    vsync = func_80085E58(-1);
    if ((D_800AD2D8 + 0x4B0) < vsync) {
        var_s0 = -1;
        func_8008C66C();
    } else {
        var_s0 = D_800AD2C8;
    }
    func_8008AA7C(arg0);
    return var_s0;
}
