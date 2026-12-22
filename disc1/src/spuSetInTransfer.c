/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 _spu_inTransfer;

/* Sets _spu_inTransfer to 0 when inTransfer is 1, otherwise to 1. */ void spuSetInTransfer(s32 inTransfer) {
    if (inTransfer == 1) {
        _spu_inTransfer = 0;
        return;
    }
    _spu_inTransfer = 1;
}
