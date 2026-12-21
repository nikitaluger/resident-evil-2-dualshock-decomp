/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 spuTransferWrite();
extern s32 gSpuTransferState;
extern s32 gSpuTransferCallback;

/**
 * Writes a block of data to SPU RAM, clamping the length to the largest single SPU transfer (0x7EFF0
 * bytes) and clearing the transfer-in-progress state when no transfer callback is installed. Returns
 * the clamped length.
 */
u32 spuWriteBlock(s32 srcAddr, u32 size) {
    u32 clampedSize;

    clampedSize = size;
    if (clampedSize > 0x7EFF0U) {
        clampedSize = 0x7EFF0;
    }
    spuTransferWrite(srcAddr, clampedSize);
    if (gSpuTransferCallback == 0) {
        gSpuTransferState = 0;
    }
    return clampedSize;
}
