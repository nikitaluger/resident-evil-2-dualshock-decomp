extern s32 spuRegs;
extern s32 gSpuAddrShift;
s32 func_80079098(s32 arg0, s32 arg1) {
    u16 temp;
    temp = *(u16 *)((arg0 * 2) + spuRegs);
    if (arg1 == -1) {
        return temp;
    }
    return temp << gSpuAddrShift;
}
