extern volatile s32 *gDmaIntCtrl;
extern s32 dmaCallbackTable[];
void biosPrintf();
extern s32 dmaBusErrorFmt;
extern s32 dmaMadrFmt;
extern s32 *dmaAddrTable;

/**
 * DMA interrupt handler: reads the pending channel flags from DICR, and for
 * each set flag acknowledges it and calls the channel's registered callback.
 * It repeats while new flags appear, and on a DMA bus error (or the master
 * interrupt bit) it dumps the DICR value and the DMA address registers through
 * the BIOS printf.
 */
void handleDmaInterrupt(void) {
    s32 ch;
    u32 pending;
    s32 *pCb;
    u32 keepMask;
    s32 one;
    s32 *pCallbacks;

    pending = ((u32) *gDmaIntCtrl >> 0x18) & 0x7F;
    if (pending != 0) {
        one = 1;
        keepMask = 0xFFFFFF;
        pCallbacks = dmaCallbackTable;
        do {
            ch = 0;
            if (pending != 0) {
                pCb = pCallbacks;
                while (1) {
                    if (ch >= 7) {
                        break;
                    }
                    if (pending & 1) {
                        *gDmaIntCtrl &= (one << (ch + 0x18)) | keepMask;
                        if (*pCb != 0) {
                            ((void (*)(void)) *pCb)();
                        }
                    }
                    pCb++;
                    pending >>= 1;
                    ch++;
                    if (pending == 0) {
                        break;
                    }
                }
            }
            pending = ((u32) *gDmaIntCtrl >> 0x18) & 0x7F;
        } while (pending != 0);
    }
    if (((*gDmaIntCtrl & 0xFF000000) == 0x80000000) || (*gDmaIntCtrl & 0x8000)) {
        biosPrintf(&dmaBusErrorFmt, *gDmaIntCtrl);
        ch = 0;
        do {
            biosPrintf(&dmaMadrFmt, ch, ((s32 *) dmaAddrTable)[ch * 4]);
            ch++;
        } while (ch < 7);
    }
}
