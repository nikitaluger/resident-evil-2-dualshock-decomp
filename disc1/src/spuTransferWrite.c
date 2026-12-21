extern u16 spuTransferAddr;
extern s32 spuTransferLock;
extern s32 gSpuAddrShift;
void spuDmaWrite(s32 arg0, s32 arg1);
void spuTransferControl();

/**
 * Writes `size` bytes from main RAM at `srcAddr` to SPU RAM at the current
 * transfer address. If a transfer is already locked, spuDmaWrite pushes the
 * data through the SPU FIFO; otherwise the transfer address and write mode are
 * programmed and a DMA write is started. Returns `size`.
 */
s32 spuTransferWrite(s32 srcAddr, s32 size) {
    if (spuTransferLock != 0) {
        spuDmaWrite(srcAddr, size);
        return size;
    }
    spuTransferControl(2, spuTransferAddr << gSpuAddrShift);
    spuTransferControl(1);
    spuTransferControl(3, srcAddr, size);
    return size;
}
