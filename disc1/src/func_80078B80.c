void func_80079160(void);
void spuDelay(void);
extern u8 *spuRegs;
extern volatile s32 *D_800AB220;
extern volatile s32 *D_800AB224;
extern volatile s32 *D_800AB228;
extern s32 D_800AB26C;

void func_80078B80(s32 arg0, s16 arg1, s32 arg2) {
    *(volatile s16 *)((u8 *)spuRegs + 0x1A6) = arg1;
    spuDelay();
    *(volatile u16 *)((u8 *)spuRegs + 0x1AA) = (u16)(*(volatile u16 *)((u8 *)spuRegs + 0x1AA) | 0x30);
    spuDelay();
    func_80079160();
    *D_800AB220 = arg0;
    *D_800AB224 = (arg2 << 0x10) | 0x10;
    D_800AB26C = 1;
    *D_800AB228 = 0x01000200;
}
