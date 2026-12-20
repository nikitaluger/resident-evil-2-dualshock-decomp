s16 func_80078FF4(s32 arg0, s32 arg1);
extern s16 spuTransferAddr;
extern s32 gSpuAddrShift;

s32 spuSetTransferAddr(s32 arg0) {
    s16 temp_v0;

    if ((u32)(arg0 - 0x1010) > 0x7EFE8U) {
        return 0;
    }
    temp_v0 = func_80078FF4(-1, arg0);
    spuTransferAddr = temp_v0;
    return (temp_v0 & 0xFFFF) << gSpuAddrShift;
}
