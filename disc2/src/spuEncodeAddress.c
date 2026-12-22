/* identical to func_80078FF4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *gSpuRegisterBase;
extern s32 gSpuAddrAlignEnabled;
extern s32 gSpuAddrShift;
extern u32 gSpuMemModeUnit;
extern s32 gSpuMemModeUnitMask;
/**
 * Encodes/aligs a SPU address and either returns it, returns the shifted register value (-1), or
 * writes the encoded address to a SPU register.
 */
u32 spuEncodeAddress(s32 regIndex, u32 addr) {
    u32 alignedAddr;
    u32 encodedAddr;
    alignedAddr = addr;
    if ((gSpuAddrAlignEnabled != 0) && ((alignedAddr % gSpuMemModeUnit) != 0)) {
        alignedAddr += gSpuMemModeUnit;
        alignedAddr &= ~gSpuMemModeUnitMask;
    }
    encodedAddr = alignedAddr >> gSpuAddrShift;
    if (regIndex != -2) {
        if (regIndex == -1) {
            return encodedAddr & 0xFFFF;
        }
        goto repair_exit;
    }
    return alignedAddr;
repair_exit:
    *(u16 *)((regIndex * 2) + (u32)gSpuRegisterBase) = encodedAddr;
    return alignedAddr;
}
