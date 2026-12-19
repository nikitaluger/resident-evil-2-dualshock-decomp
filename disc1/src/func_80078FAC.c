extern s32 spuRegs;
extern s32 gSpuAddrShift;

void func_80078FAC(s32 arg0, u32 arg1, s32 arg2) {
    if (arg2 == 0) {
        *(volatile u16 *)((arg0 * 2) + spuRegs) = arg1;
    } else {
        *(volatile u16 *)((arg0 * 2) + spuRegs) = arg1 >> gSpuAddrShift;
    }
}
