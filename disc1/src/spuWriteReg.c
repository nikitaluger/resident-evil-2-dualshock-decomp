extern s32 spuRegs;
extern s32 gSpuAddrShift;

/**
 * Writes a 16-bit value to the SPU register at spuRegs + regIndex*2. When applyShift is nonzero the
 * value is first right-shifted by gSpuAddrShift, the conversion from bytes to SPU address units used
 * by address-valued registers.
 */
void spuWriteReg(s32 regIndex, u32 value, s32 applyShift) {
    if (applyShift == 0) {
        *(volatile u16 *)((regIndex * 2) + spuRegs) = value;
    } else {
        *(volatile u16 *)((regIndex * 2) + spuRegs) = value >> gSpuAddrShift;
    }
}
