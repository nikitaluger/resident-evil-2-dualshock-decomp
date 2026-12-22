/* identical to func_80078AC0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *gSpuRegisterBase;
extern s32 gSpuTransferDir;
extern void (*volatile gSpuDmaCallbackAddr)(void);
void spuDelay(void);
void func_8009568C(u32 arg0, s32 arg1);

/* Waits for an SPU DMA transfer to complete: triggers a delay if the transfer direction is clear, clears the DMA bits in the SPU status register, polls until they clear (with a timeout), then calls the registered completion callback or falls back to func_8009568C. */ void spuWaitDma(void) {
    u32 timeout;

    if (gSpuTransferDir == 0) {
        spuDelay();
    }
    *(volatile u16 *)((u8 *)gSpuRegisterBase + 0x1AA) &= 0xFFCF;
    timeout = 0;
    if ((*(volatile u16 *)((u8 *)gSpuRegisterBase + 0x1AA) & 0x30) != 0) {
        while (1) {
            timeout++;
            if (timeout >= 0xF01) {
                break;
            }
            if ((*(volatile u16 *)((u8 *)gSpuRegisterBase + 0x1AA) & 0x30) == 0) {
                timeout--;
                break;
            }
        }
    }
    if (gSpuDmaCallbackAddr != NULL) {
        gSpuDmaCallbackAddr();
    } else {
        func_8009568C(0xF0000009, 0x20);
    }
}
