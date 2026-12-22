void spuSetDmaCallback(s32);
s32 CloseEvent(s32);
s32 DisableEvent(s32);
s32 EnterCriticalSection(void);
s32 ExitCriticalSection(void);
extern volatile s32 gSpuTransferCallback;
extern volatile s32 gSpuTransferStatus;
extern s32 gSpuTransferEvent;
extern s32 gSpuTransferInit;

/**
 * Shuts down the SPU transfer buffer: clears the transfer state and saved completion callback,
 * unregisters the transfer-done handler, then closes and disables the transfer event inside a critical
 * section.
 */
void spuExitTransferBuffer(void) {
    if (gSpuTransferInit == 1) {
        gSpuTransferInit = 0;
        EnterCriticalSection();
        gSpuTransferCallback = 0;
        gSpuTransferStatus = 0;
        spuSetDmaCallback(0);
        CloseEvent(gSpuTransferEvent);
        DisableEvent(gSpuTransferEvent);
        ExitCriticalSection();
    }
}
