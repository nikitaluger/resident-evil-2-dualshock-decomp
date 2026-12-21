/* identical to func_8008C628 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 vblankTimer(s32 arg0);
s32 cdCopyReadyResult(s32 arg0);
void cdReadStop(void);
extern s32 cdReadSectorsLeft;
extern s32 cdReadStartTick;

s32 func_8008C5E0(s32 arg0) {
    s32 var_s0;
    s32 vsync;

    vsync = vblankTimer(-1);
    if ((cdReadStartTick + 0x4B0) < vsync) {
        var_s0 = -1;
        cdReadStop();
    } else {
        var_s0 = cdReadSectorsLeft;
    }
    cdCopyReadyResult(arg0);
    return var_s0;
}
