extern u16 spuTransferAddr;
extern s32 spuTransferLock;
extern s32 gSpuAddrShift;
void spuDmaWrite(s32 arg0, s32 arg1);
void spuTransferControl();

s32 func_80078EBC(s32 arg0, s32 arg1) {
    if (spuTransferLock != 0) {
        spuDmaWrite(arg0, arg1);
        return arg1;
    }
    spuTransferControl(2, spuTransferAddr << gSpuAddrShift);
    spuTransferControl(1);
    spuTransferControl(3, arg0, arg1);
    return arg1;
}
