/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gSpuTransferState;

/* Sets gSpuTransferState to 0 when inTransfer is 1, otherwise to 1. */ void spuSetInTransfer(s32 inTransfer) {
    if (inTransfer == 1) {
        gSpuTransferState = 0;
        return;
    }
    gSpuTransferState = 1;
}
