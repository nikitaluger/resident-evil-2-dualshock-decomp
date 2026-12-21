/* identical to func_80085B2C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 spuDoDmaTransfer();
extern s32 gSpuTransferBusy;
extern s32 gSpuDmaCallback;

u32 func_80085AE4(s32 arg0, u32 arg1) {
    u32 var_s0;

    var_s0 = arg1;
    if (var_s0 > 0x7EFF0U) {
        var_s0 = 0x7EFF0;
    }
    spuDoDmaTransfer(arg0, var_s0);
    if (gSpuDmaCallback == 0) {
        gSpuTransferBusy = 0;
    }
    return var_s0;
}
