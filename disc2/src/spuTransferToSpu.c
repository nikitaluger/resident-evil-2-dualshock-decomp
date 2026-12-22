/* identical to func_80085D44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 spuDoDmaTransfer();
u16 spuEncodeAddress();
extern u16 g_spuMemAddr;
extern s32 gSpuAddrShift;
extern s32 gSpuTransferBusy;
extern s32 gSpuDmaCallbackAddr;

/* Transfers size bytes from main RAM address arg0 to the SPU at the current SPU memory address, clamping size to the max transfer limit, advancing the SPU memory pointer, and clearing the transfer-busy flag when no DMA callback is set; returns the clamped transfer size. */ u32 spuTransferToSpu(s32 destAddr, u32 size) {
    s32 spuAddrBase;
    u32 clampedSize;

    clampedSize = size;
    if (clampedSize > 0x7EFF0U) {
        clampedSize = 0x7EFF0;
    }
    spuAddrBase = g_spuMemAddr << gSpuAddrShift;
    spuDoDmaTransfer(destAddr, clampedSize);
    g_spuMemAddr = spuEncodeAddress(-1, spuAddrBase + clampedSize);
    if (gSpuDmaCallbackAddr == 0) {
        gSpuTransferBusy = 0;
    }
    return clampedSize;
}
