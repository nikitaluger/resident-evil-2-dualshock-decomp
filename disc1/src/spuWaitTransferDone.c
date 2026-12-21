extern void *spuRegs;
extern s32 gSpuDmaBusy;
extern void (*volatile gSpuTransferCallback)(void);
void spuDelay(void);
void deliverEvent(u32 arg0, s32 arg1);

/**
 * Waits for the SPU transfer in progress to finish: it clears the transfer bits of the SPU control
 * register, polls them with a timeout, then invokes the saved transfer callback (or signals the SPU
 * event when none is installed).
 */
void spuWaitTransferDone(void) {
    u32 timeout;

    if (gSpuDmaBusy == 0) {
        spuDelay();
    }
    *(volatile u16 *)((u8 *)spuRegs + 0x1AA) &= 0xFFCF;
    timeout = 0;
    if ((*(volatile u16 *)((u8 *)spuRegs + 0x1AA) & 0x30) != 0) {
        while (1) {
            timeout++;
            if (timeout >= 0xF01) {
                break;
            }
            if ((*(volatile u16 *)((u8 *)spuRegs + 0x1AA) & 0x30) == 0) {
                timeout--;
                break;
            }
        }
    }
    if (gSpuTransferCallback != NULL) {
        gSpuTransferCallback();
    } else {
        deliverEvent(0xF0000009, 0x20);
    }
}
