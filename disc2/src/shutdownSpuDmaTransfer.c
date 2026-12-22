/* identical to func_8007CBE8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void installSpuDmaIntrHandler(s32);
s32 spuCloseTransferChannel(s32);
s32 spuStopTransfer(s32);
s32 EnterCriticalSection(void);
s32 ExitCriticalSection(void);
extern volatile s32 gSpuDmaCallbackAddr;
extern volatile s32 gSpuDmaPending;
extern s32 gSpuDmaChannel;
extern s32 gSpuDmaInitialized;

/* Shuts down the SPU DMA transfer channel if it was initialized: clears the callback address and pending flag, removes the interrupt handler, then stops and closes the channel under interrupt protection. */ void shutdownSpuDmaTransfer(void) {
    if (gSpuDmaInitialized == 1) {
        gSpuDmaInitialized = 0;
        EnterCriticalSection();
        gSpuDmaCallbackAddr = 0;
        gSpuDmaPending = 0;
        installSpuDmaIntrHandler(0);
        spuCloseTransferChannel(gSpuDmaChannel);
        spuStopTransfer(gSpuDmaChannel);
        ExitCriticalSection();
    }
}
