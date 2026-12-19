/* identical to func_80078C2C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef char *va_list;
#define va_start(__AP,__LASTARG) (__AP = (char *)&(__LASTARG) + sizeof(__LASTARG))
#define va_arg(__AP,__type) (*(__type *)(((__AP += sizeof(__type))) - sizeof(__type)))
#define va_end(__AP) ((void)0)
typedef struct { u8 pad[0x1A6]; u16 trans_addr; u8 pad1[2]; u16 spucnt; } SPU_RXX;
union SpuUnion { volatile SPU_RXX rxx; };
extern union SpuUnion *D_800AB1D8;
extern volatile s32 *D_800AB1DC;
extern volatile s32 *D_800AB1E0;
extern volatile s32 *D_800AB1E4;
extern u16 D_800AB1F0;
extern s32 D_800AB200;
extern s32 D_800AB228;
extern s32 D_800AB22C;
extern s32 D_800AB230;
extern void func_800790EC(void);
extern void func_80079118(void);
#define SPU_CTRL_MASK_SRAM_TRANSFER_MODE ((1 << 4) | (1 << 5))
#define SPU_CTRL_MASK_TRANSFER_DMA_WRITE (2 << 4)
#define SPU_CTRL_MASK_TRANSFER_DMA_READ (3 << 4)
s32 func_80078BE4(s32 arg0, ...) {
    unsigned channelControl;
    unsigned i;
    unsigned addr;
    va_list args;
    unsigned arg;
    u16 mode;
    u16 cnt;

    va_start(args, arg0);
    switch (arg0) {
    case 2:
        arg = va_arg(args, unsigned);
        D_800AB1F0 = arg >> D_800AB200;
        D_800AB1D8->rxx.trans_addr = D_800AB1F0;
        break;
    case 1:
        D_800AB228 = 0;
        i = 0;
        while (D_800AB1D8->rxx.trans_addr != D_800AB1F0) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        cnt = D_800AB1D8->rxx.spucnt;
        cnt &= ~SPU_CTRL_MASK_SRAM_TRANSFER_MODE;
        cnt |= SPU_CTRL_MASK_TRANSFER_DMA_WRITE;
        D_800AB1D8->rxx.spucnt = cnt;
        break;
    case 0:
        D_800AB228 = 1;
        i = 0;
        while (D_800AB1D8->rxx.trans_addr != D_800AB1F0) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        cnt = D_800AB1D8->rxx.spucnt;
        cnt &= ~SPU_CTRL_MASK_SRAM_TRANSFER_MODE;
        cnt |= SPU_CTRL_MASK_TRANSFER_DMA_READ;
        D_800AB1D8->rxx.spucnt = cnt;
        break;
    case 3:
        if (D_800AB228 == 1) {
            mode = SPU_CTRL_MASK_TRANSFER_DMA_READ;
        } else {
            mode = SPU_CTRL_MASK_TRANSFER_DMA_WRITE;
        }
        i = 0;
        while (
            (D_800AB1D8->rxx.spucnt & SPU_CTRL_MASK_SRAM_TRANSFER_MODE) != mode) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        if (D_800AB228 == 1) {
            func_80079118();
        } else {
            func_800790EC();
        }
        arg = va_arg(args, unsigned);
        D_800AB22C = arg;
        arg = va_arg(args, unsigned);
        D_800AB230 = arg / 0x40;
        D_800AB230 += (arg % 0x40) ? 1 : 0;
        *D_800AB1DC = D_800AB22C;
        *D_800AB1E0 = (D_800AB230 << 0x10) | 0x10;
        if (D_800AB228 == 1) {
            channelControl = 0x01000200;
        } else {
            channelControl = 0x01000201;
        }
        *D_800AB1E4 = channelControl;
        break;
    }
    return 0;
}
