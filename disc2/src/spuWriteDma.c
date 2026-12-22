typedef struct {
    u8 pad0[0x1A6];
    volatile u16 transferAddr;
    volatile u16 transferData;
    volatile u16 transferCtrl;
    u8 pad1AC[0x2];
    volatile u16 transferStatus;
} SpuRegs;

extern void *gSpuRegisterBase;
extern u16 g_spuMemAddr;
extern u8 g_spuTimeoutFormat;
extern u8 g_spuWrdyWaitMsg;
extern u8 g_spuDmafWaitMsg;

void spuDelay(void);
void biosPrintf(void *arg0, void *arg1);

/**
 * Uploads 16-bit words to SPU RAM: points the transfer address at g_spuMemAddr,
 * then writes the data in chunks of up to 0x40 words, starting each chunk and
 * waiting for the transfer to finish.  A stuck transfer is reported through
 * biosPrintf after 0xF01 waits.  Clears the transfer-mode bits when done.
 */
void spuWriteDma(u16 *data, u32 length) {
    u32 len;
    u16 *src;
    u16 savedAddr;
    u16 ctrl;
    s32 chunk;
    s32 i;
    u32 waitCount;

    len = length;
    src = data;
    savedAddr = ((SpuRegs *)gSpuRegisterBase)->transferStatus & 0x7FF;
    ((SpuRegs *)gSpuRegisterBase)->transferAddr = g_spuMemAddr;
    spuDelay();
    while (len != 0) {
        chunk = 0x40;
        if (len < 0x41) {
            chunk = len;
        }
        for (i = 0; i < chunk; i += 2) {
            ((SpuRegs *)gSpuRegisterBase)->transferData = *src++;
        }
        ctrl = ((SpuRegs *)gSpuRegisterBase)->transferCtrl;
        ctrl = (ctrl & 0xFFCF) | 0x10;
        ((SpuRegs *)gSpuRegisterBase)->transferCtrl = ctrl;
        spuDelay();
        waitCount = 0;
        while (((SpuRegs *)gSpuRegisterBase)->transferStatus & 0x400) {
            if (++waitCount >= 0xF01) {
                biosPrintf(&g_spuTimeoutFormat, &g_spuWrdyWaitMsg);
                break;
            }
        }
        spuDelay();
        len -= chunk;
        spuDelay();
    }
    ctrl = ((SpuRegs *)gSpuRegisterBase)->transferCtrl;
    waitCount = 0;
    ctrl &= 0xFFCF;
    ((SpuRegs *)gSpuRegisterBase)->transferCtrl = ctrl;
    while ((((SpuRegs *)gSpuRegisterBase)->transferStatus & 0x7FF) != savedAddr) {
        if (++waitCount >= 0xF01) {
            biosPrintf(&g_spuTimeoutFormat, &g_spuDmafWaitMsg);
            break;
        }
    }
}
