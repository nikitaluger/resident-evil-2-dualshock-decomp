/* identical to func_800868BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *gDmaIntCtrl;
extern s32 dmaCallbackTable;
extern void InterruptCallback(s32, void *);
extern void func_80086AF0(s32 *, s32);
extern void setDmaCallback(void);
extern void handleDmaInterrupt(void);

void *func_80086874(void) {
    func_80086AF0(&dmaCallbackTable, 8);
    *gDmaIntCtrl = 0;
    InterruptCallback(3, handleDmaInterrupt);
    return setDmaCallback;
}
