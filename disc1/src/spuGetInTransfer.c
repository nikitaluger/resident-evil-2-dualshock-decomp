/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gSpuTransferState;

/* Returns true while the SPU transfer is not in progress (transfer state != 1), i.e. idle/done. */ s32 spuGetInTransfer(void) {
    return gSpuTransferState != 1;
}
