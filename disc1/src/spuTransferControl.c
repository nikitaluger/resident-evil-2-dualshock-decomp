typedef char *va_list;
#define va_start(__AP,__LASTARG) (__AP = (char *)&(__LASTARG) + sizeof(__LASTARG))
#define va_arg(__AP,__type) (*(__type *)(((__AP += sizeof(__type))) - sizeof(__type)))
#define va_end(__AP) ((void)0)

typedef struct { u8 pad[0x1A6]; u16 trans_addr; u8 pad1[2]; u16 spucnt; } SPU_RXX;
union SpuUnion { volatile SPU_RXX rxx; };
extern union SpuUnion *spuRegs;
extern volatile s32 *pDma4Madr;
extern volatile s32 *pDma4Bcr;
extern volatile s32 *pDma4Chcr;
extern u16 spuTransferAddr;
extern s32 gSpuAddrShift;
extern s32 gSpuDmaBusy;
extern s32 gSpuDmaSourceAddr;
extern s32 gSpuDmaBlockCount;
extern void spuSetDmaWriteAccessDelay(void);
extern void spuSetAccessDelay(void);

#define SPU_CTRL_MASK_SRAM_TRANSFER_MODE ((1 << 4) | (1 << 5))
#define SPU_CTRL_MASK_TRANSFER_DMA_WRITE (2 << 4)
#define SPU_CTRL_MASK_TRANSFER_DMA_READ (3 << 4)

/**
 * Controls SPU DMA transfers: sets the transfer address, selects read/write
 * mode, or starts a DMA transfer with the requested address and size.
 */
s32 spuTransferControl(s32 command, ...) {
    unsigned channelControl;
    unsigned i;
    unsigned addr;
    va_list args;
    unsigned arg;
    u16 mode;
    u16 cnt;

    va_start(args, command);
    switch (command) {
    case 2:
        arg = va_arg(args, unsigned);
        spuTransferAddr = arg >> gSpuAddrShift;
        spuRegs->rxx.trans_addr = spuTransferAddr;
        break;
    case 1:
        gSpuDmaBusy = 0;
        i = 0;
        while (spuRegs->rxx.trans_addr != spuTransferAddr) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        cnt = spuRegs->rxx.spucnt;
        cnt &= ~SPU_CTRL_MASK_SRAM_TRANSFER_MODE;
        cnt |= SPU_CTRL_MASK_TRANSFER_DMA_WRITE;
        spuRegs->rxx.spucnt = cnt;
        break;
    case 0:
        gSpuDmaBusy = 1;
        i = 0;
        while (spuRegs->rxx.trans_addr != spuTransferAddr) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        cnt = spuRegs->rxx.spucnt;
        cnt &= ~SPU_CTRL_MASK_SRAM_TRANSFER_MODE;
        cnt |= SPU_CTRL_MASK_TRANSFER_DMA_READ;
        spuRegs->rxx.spucnt = cnt;
        break;
    case 3:
        if (gSpuDmaBusy == 1) {
            mode = SPU_CTRL_MASK_TRANSFER_DMA_READ;
        } else {
            mode = SPU_CTRL_MASK_TRANSFER_DMA_WRITE;
        }
        i = 0;
        while (
            (spuRegs->rxx.spucnt & SPU_CTRL_MASK_SRAM_TRANSFER_MODE) != mode) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        if (gSpuDmaBusy == 1) {
            spuSetAccessDelay();
        } else {
            spuSetDmaWriteAccessDelay();
        }
        arg = va_arg(args, unsigned);
        gSpuDmaSourceAddr = arg;
        arg = va_arg(args, unsigned);
        gSpuDmaBlockCount = arg / 0x40;
        gSpuDmaBlockCount += (arg % 0x40) ? 1 : 0;
        *pDma4Madr = gSpuDmaSourceAddr;
        *pDma4Bcr = (gSpuDmaBlockCount << 0x10) | 0x10;
        if (gSpuDmaBusy == 1) {
            channelControl = 0x01000200;
        } else {
            channelControl = 0x01000201;
        }
        *pDma4Chcr = channelControl;
        break;
    }
    return 0;
}
