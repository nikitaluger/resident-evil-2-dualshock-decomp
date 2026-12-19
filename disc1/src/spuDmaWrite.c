typedef struct {
    u8 pad0[0x1A6];
    volatile u16 transferAddr;
    volatile u16 transferFifo;
    volatile u16 transferCtrl;
    u8 pad1AC[0x2];
    volatile u16 transferStatus;
} SpuRegs;

extern void *spuRegs;
extern u16 spuTransferAddr;
extern u8 spuTimeoutFmt;
extern u8 spuWaitWrdyStr;
extern u8 spuWaitDmafStr;

void spuDelay(void);
void biosA0Printf(void *arg0, void *arg1);

/**
 * Uploads `size` bytes from `pData` into SPU RAM in chunks of at most 0x40
 * bytes, waiting on the transfer status after each chunk and restoring the
 * transfer control bits afterwards. Prints a timeout message if the SPU does
 * not become ready.
 */
void spuDmaWrite(u16 *pData, u32 size) {
    u32 remaining;
    u16 *src;
    u16 savedStatus;
    u16 ctrl;
    s32 chunk;
    s32 i;
    u32 timeout;

    remaining = size;
    src = pData;
    savedStatus = ((SpuRegs *)spuRegs)->transferStatus & 0x7FF;
    ((SpuRegs *)spuRegs)->transferAddr = spuTransferAddr;
    spuDelay();
    while (remaining != 0) {
        chunk = 0x40;
        if (remaining < 0x41) {
            chunk = remaining;
        }
        for (i = 0; i < chunk; i += 2) {
            ((SpuRegs *)spuRegs)->transferFifo = *src++;
        }
        ctrl = ((SpuRegs *)spuRegs)->transferCtrl;
        ctrl = (ctrl & 0xFFCF) | 0x10;
        ((SpuRegs *)spuRegs)->transferCtrl = ctrl;
        spuDelay();
        timeout = 0;
        while (((SpuRegs *)spuRegs)->transferStatus & 0x400) {
            if (++timeout >= 0xF01) {
                biosA0Printf(&spuTimeoutFmt, &spuWaitWrdyStr);
                break;
            }
        }
        spuDelay();
        remaining -= chunk;
        spuDelay();
    }
    ctrl = ((SpuRegs *)spuRegs)->transferCtrl;
    timeout = 0;
    ctrl &= 0xFFCF;
    ((SpuRegs *)spuRegs)->transferCtrl = ctrl;
    while ((((SpuRegs *)spuRegs)->transferStatus & 0x7FF) != savedStatus) {
        if (++timeout >= 0xF01) {
            biosA0Printf(&spuTimeoutFmt, &spuWaitDmafStr);
            break;
        }
    }
}
