/* identical to func_80079098 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSpuRegisterBase;
extern s32 gSpuAddrShift;
/**
 * Reads a 16-bit value from the SPU register file: arg0 is the register index and arg1 selects the
 * return form (-1 returns the raw halfword, otherwise the value is shifted left by gSpuAddrShift to
 * build a 32-bit address).
 */
s32 spuReadRegister(s32 regIndex, s32 keepRaw) {
    u16 temp;
    temp = *(u16 *)((regIndex * 2) + gSpuRegisterBase);
    if (keepRaw == -1) {
        return temp;
    }
    return temp << gSpuAddrShift;
}
