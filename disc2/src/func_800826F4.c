/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gSpuTransferBusy;

s32 func_800826F4(void) {
    return gSpuTransferBusy != 1;
}
