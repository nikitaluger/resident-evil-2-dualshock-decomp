typedef char *va_list;
#define va_start(__AP,__LASTARG) (__AP = (char *)&(__LASTARG) + sizeof(__LASTARG))
#define va_arg(__AP,__type) (*(__type *)(((__AP += sizeof(__type))) - sizeof(__type)))
#define va_end(__AP) ((void)0)

typedef struct { u8 pad[0x1A6]; u16 trans_addr; u8 pad1[2]; u16 spucnt; } SPU_RXX;
union SpuUnion { volatile SPU_RXX rxx; };
extern union SpuUnion *spuRegs;
extern volatile s32 *D_800AB220;
extern volatile s32 *D_800AB224;
extern volatile s32 *D_800AB228;
extern u16 spuTransferAddr;
extern s32 gSpuAddrShift;
extern s32 D_800AB26C;
extern s32 D_800AB270;
extern s32 D_800AB274;
extern void func_80079134(void);
extern void func_80079160(void);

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
        D_800AB26C = 0;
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
        D_800AB26C = 1;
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
        if (D_800AB26C == 1) {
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
        if (D_800AB26C == 1) {
            func_80079160();
        } else {
            func_80079134();
        }
        arg = va_arg(args, unsigned);
        D_800AB270 = arg;
        arg = va_arg(args, unsigned);
        D_800AB274 = arg / 0x40;
        D_800AB274 += (arg % 0x40) ? 1 : 0;
        *D_800AB220 = D_800AB270;
        *D_800AB224 = (D_800AB274 << 0x10) | 0x10;
        if (D_800AB26C == 1) {
            channelControl = 0x01000200;
        } else {
            channelControl = 0x01000201;
        }
        *D_800AB228 = channelControl;
        break;
    }
    return 0;
}
