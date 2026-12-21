extern volatile s32 *pDmaIrqControl;
extern s32 dmaChannelHandlers[];

/**
 * Registers or clears the completion handler for one DMA channel and enables or disables that
 * channel's interrupt (and the master IRQ) in DICR. Returns the handler that was previously installed.
 */
s32 dmaSetChannelHandler(s32 channel, s32 handler) {
    s32 oldHandler = dmaChannelHandlers[channel];
    if (handler != oldHandler) {
        if (handler != 0) {
            dmaChannelHandlers[channel] = handler;
            *pDmaIrqControl = (*pDmaIrqControl & 0xFFFFFF) | 0x800000 | (1 << (channel + 0x10));
        } else {
            dmaChannelHandlers[channel] = 0;
            *pDmaIrqControl = ((*pDmaIrqControl & 0xFFFFFF) | 0x800000) & ~(1 << (channel + 0x10));
        }
    }
    return oldHandler;
}
