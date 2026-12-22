/* identical to func_80082710 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gSpuTransferBusy;

/**
 * Sets or clears the SPU transfer-busy flag: passing 1 marks the transfer finished (flag cleared),
 * anything else marks it busy. Callers bracket VAB/voice uploads with it so the sound driver waits for
 * the transfer.
 */
void spuSetTransferBusy(s32 done) {
    if (done == 1) {
        gSpuTransferBusy = 0;
        return;
    }
    gSpuTransferBusy = 1;
}
