extern s32 spuRegs;
extern s32 gSpuAddrShift;
/**
 * Reads a 16-bit SPU register at the given halfword index. When mode is -1 the raw register value is
 * returned; otherwise the value is converted from SPU address units to bytes by shifting left by
 * gSpuAddrShift.
 */
s32 spuReadRegister(s32 regIndex, s32 mode) {
    u16 value;
    value = *(u16 *)((regIndex * 2) + spuRegs);
    if (mode == -1) {
        return value;
    }
    return value << gSpuAddrShift;
}
