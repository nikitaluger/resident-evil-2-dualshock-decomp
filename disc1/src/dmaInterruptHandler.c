void biosA0Printf();
extern s32 dmaBusErrorFormat;
extern s32 dmaMadrFormat;
extern s32 *pDmaChannelRegs;

/**
 * DMA interrupt handler: services the pending DMA channel IRQs by acknowledging each flag and calling
 * that channel's registered handler, re-reading the flags after each pass. If the master IRQ flag or
 * the force-IRQ bit is set, it prints the DMA error code and every channel's MADR through the BIOS
 * printf.
 */
void dmaInterruptHandler(void) {
    s32 channel;
    u32 pendingIrqs;
    s32 *handler;
    u32 lowMask;
    s32 one;
    s32 *handlers;

    pendingIrqs = ((u32) *pDmaIrqControl >> 0x18) & 0x7F;
    if (pendingIrqs != 0) {
        one = 1;
        lowMask = 0xFFFFFF;
        handlers = dmaChannelHandlers;
        do {
            channel = 0;
            if (pendingIrqs != 0) {
                handler = handlers;
                while (1) {
                    if (channel >= 7) {
                        break;
                    }
                    if (pendingIrqs & 1) {
                        *pDmaIrqControl &= (one << (channel + 0x18)) | lowMask;
                        if (*handler != 0) {
                            ((void (*)(void)) *handler)();
                        }
                    }
                    handler++;
                    pendingIrqs >>= 1;
                    channel++;
                    if (pendingIrqs == 0) {
                        break;
                    }
                }
            }
            pendingIrqs = ((u32) *pDmaIrqControl >> 0x18) & 0x7F;
        } while (pendingIrqs != 0);
    }
    if (((*pDmaIrqControl & 0xFF000000) == 0x80000000) || (*pDmaIrqControl & 0x8000)) {
        biosA0Printf(&dmaBusErrorFormat, *pDmaIrqControl);
        channel = 0;
        do {
            biosA0Printf(&dmaMadrFormat, channel, ((s32 *) pDmaChannelRegs)[channel * 4]);
            channel++;
        } while (channel < 7);
    }
}
