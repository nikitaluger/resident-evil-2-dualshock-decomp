/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 spuTransferWrite();
u16 spuSetTransferAddress();
extern u16 spuTransferAddr;
extern s32 gSpuAddrShift;
extern s32 gSpuTransferState;
extern s32 gSpuTransferCallback;

/**
 * Copies a chunk of VAB body data to the SPU at the current transfer address, capped at 0x7EFF0 bytes.
 * Advances the SPU transfer address by the chunk size and clears the transfer state when no transfer
 * is pending. Returns the number of bytes written.
 */
u32 spuWriteVabDataPartly(s32 dataAddr, u32 size) {
    s32 spuAddr;
    u32 transferSize;

    transferSize = size;
    if (transferSize > 0x7EFF0U) {
        transferSize = 0x7EFF0;
    }
    spuAddr = spuTransferAddr << gSpuAddrShift;
    spuTransferWrite(dataAddr, transferSize);
    spuTransferAddr = spuSetTransferAddress(-1, spuAddr + transferSize);
    if (gSpuTransferCallback == 0) {
        gSpuTransferState = 0;
    }
    return transferSize;
}
