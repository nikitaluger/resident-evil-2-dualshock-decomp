/* identical to func_80086A90 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *gDmaIntCtrl;
extern s32 dmaCallbackTable[];

/**
 * Registers or clears a DMA-channel completion callback and updates the DMA interrupt control register
 * to enable or disable that channel's interrupt. Returns the previously registered callback for the
 * channel.
 */
s32 setDmaCallback(s32 channel, s32 callback) {
    s32 previousCallback = dmaCallbackTable[channel];
    if (callback != previousCallback) {
        if (callback != 0) {
            dmaCallbackTable[channel] = callback;
            *gDmaIntCtrl = (*gDmaIntCtrl & 0xFFFFFF) | 0x800000 | (1 << (channel + 0x10));
        } else {
            dmaCallbackTable[channel] = 0;
            *gDmaIntCtrl = ((*gDmaIntCtrl & 0xFFFFFF) | 0x800000) & ~(1 << (channel + 0x10));
        }
    }
    return previousCallback;
}
