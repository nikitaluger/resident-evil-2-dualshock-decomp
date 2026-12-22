/* identical to func_80078C2C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef char *va_list;
#define va_start(__AP,__LASTARG) (__AP = (char *)&(__LASTARG) + sizeof(__LASTARG))
#define va_arg(__AP,__type) (*(__type *)(((__AP += sizeof(__type))) - sizeof(__type)))
#define va_end(__AP) ((void)0)
typedef struct { u8 pad[0x1A6]; u16 trans_addr; u8 pad1[2]; u16 spucnt; } SPU_RXX;
union SpuUnion { volatile SPU_RXX rxx; };
extern union SpuUnion *gSpuRegisterBase;
extern volatile s32 *g_spuDmaMadr;
extern volatile s32 *g_spuDmaBcr;
extern volatile s32 *g_spuDmaChcr;
extern u16 g_spuMemAddr;
extern s32 gSpuAddrShift;
extern s32 gSpuTransferDir;
extern s32 g_spuTransferAddr;
extern s32 g_spuTransferBlocks;
extern void spuPrepareDmaWrite(void);
extern void spuPrepareDmaRead(void);
#define SPU_CTRL_MASK_SRAM_TRANSFER_MODE ((1 << 4) | (1 << 5))
#define SPU_CTRL_MASK_TRANSFER_DMA_WRITE (2 << 4)
#define SPU_CTRL_MASK_TRANSFER_DMA_READ (3 << 4)
/**
 * Controls SPU DMA transfers: depending on the command it sets the SPU transfer address (2), starts a
 * DMA write (1) or read (0), or (3) waits for the selected mode and kicks the actual block transfer
 * using the address and size passed as varargs. Returns -2 if the SPU does not become ready in time,
 * otherwise 0.
 */
s32 spuTransfer(s32 command, ...) {
    unsigned dmaCtrl;
    unsigned waitCount;
    unsigned addr;
    va_list args;
    unsigned argValue;
    u16 transferMode;
    u16 spuCnt;

    va_start(args, command);
    switch (command) {
    case 2:
        argValue = va_arg(args, unsigned);
        g_spuMemAddr = argValue >> gSpuAddrShift;
        gSpuRegisterBase->rxx.trans_addr = g_spuMemAddr;
        break;
    case 1:
        gSpuTransferDir = 0;
        waitCount = 0;
        while (gSpuRegisterBase->rxx.trans_addr != g_spuMemAddr) {
            if (++waitCount > 0xF00) {
                return -2;
            }
        }
        spuCnt = gSpuRegisterBase->rxx.spucnt;
        spuCnt &= ~SPU_CTRL_MASK_SRAM_TRANSFER_MODE;
        spuCnt |= SPU_CTRL_MASK_TRANSFER_DMA_WRITE;
        gSpuRegisterBase->rxx.spucnt = spuCnt;
        break;
    case 0:
        gSpuTransferDir = 1;
        waitCount = 0;
        while (gSpuRegisterBase->rxx.trans_addr != g_spuMemAddr) {
            if (++waitCount > 0xF00) {
                return -2;
            }
        }
        spuCnt = gSpuRegisterBase->rxx.spucnt;
        spuCnt &= ~SPU_CTRL_MASK_SRAM_TRANSFER_MODE;
        spuCnt |= SPU_CTRL_MASK_TRANSFER_DMA_READ;
        gSpuRegisterBase->rxx.spucnt = spuCnt;
        break;
    case 3:
        if (gSpuTransferDir == 1) {
            transferMode = SPU_CTRL_MASK_TRANSFER_DMA_READ;
        } else {
            transferMode = SPU_CTRL_MASK_TRANSFER_DMA_WRITE;
        }
        waitCount = 0;
        while (
            (gSpuRegisterBase->rxx.spucnt & SPU_CTRL_MASK_SRAM_TRANSFER_MODE) != transferMode) {
            if (++waitCount > 0xF00) {
                return -2;
            }
        }
        if (gSpuTransferDir == 1) {
            spuPrepareDmaRead();
        } else {
            spuPrepareDmaWrite();
        }
        argValue = va_arg(args, unsigned);
        g_spuTransferAddr = argValue;
        argValue = va_arg(args, unsigned);
        g_spuTransferBlocks = argValue / 0x40;
        g_spuTransferBlocks += (argValue % 0x40) ? 1 : 0;
        *g_spuDmaMadr = g_spuTransferAddr;
        *g_spuDmaBcr = (g_spuTransferBlocks << 0x10) | 0x10;
        if (gSpuTransferDir == 1) {
            dmaCtrl = 0x01000200;
        } else {
            dmaCtrl = 0x01000201;
        }
        *g_spuDmaChcr = dmaCtrl;
        break;
    }
    return 0;
}
