/* identical to func_80082710 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gSpuTransferBusy;

void spuSetTransferBusy(s32 arg0) {
    if (arg0 == 1) {
        gSpuTransferBusy = 0;
        return;
    }
    gSpuTransferBusy = 1;
}
