s32 func_80085EA0(s32 arg0);
s32 func_8008AAC4(s32 arg0);
void func_8008C6B4(void);
extern s32 D_800AD30C;
extern s32 D_800AD31C;

s32 func_8008C628(s32 arg0) {
    s32 var_s0;
    s32 vsync;

    vsync = func_80085EA0(-1);
    if ((D_800AD31C + 0x4B0) < vsync) {
        var_s0 = -1;
        func_8008C6B4();
    } else {
        var_s0 = D_800AD30C;
    }
    func_8008AAC4(arg0);
    return var_s0;
}
