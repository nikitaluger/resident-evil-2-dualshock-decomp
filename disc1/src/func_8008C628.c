s32 func_80085EA0(s32 arg0);
s32 func_8008AAC4(s32 arg0);
void dsReadFinish(void);
extern s32 gDsReadBlockCount;
extern s32 gDsReadStartTick;

s32 func_8008C628(s32 arg0) {
    s32 var_s0;
    s32 vsync;

    vsync = func_80085EA0(-1);
    if ((gDsReadStartTick + 0x4B0) < vsync) {
        var_s0 = -1;
        dsReadFinish();
    } else {
        var_s0 = gDsReadBlockCount;
    }
    func_8008AAC4(arg0);
    return var_s0;
}
