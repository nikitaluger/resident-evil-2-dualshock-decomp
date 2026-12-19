extern volatile s32 *pDmaIrqControl;
extern s32 dmaChannelHandlers[];

s32 func_80086A90(s32 arg0, s32 arg1) {
    s32 old = dmaChannelHandlers[arg0];
    if (arg1 != old) {
        if (arg1 != 0) {
            dmaChannelHandlers[arg0] = arg1;
            *pDmaIrqControl = (*pDmaIrqControl & 0xFFFFFF) | 0x800000 | (1 << (arg0 + 0x10));
        } else {
            dmaChannelHandlers[arg0] = 0;
            *pDmaIrqControl = ((*pDmaIrqControl & 0xFFFFFF) | 0x800000) & ~(1 << (arg0 + 0x10));
        }
    }
    return old;
}
