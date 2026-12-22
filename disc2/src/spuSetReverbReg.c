/* identical to spuEncodeAddress in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSpuRegisterBase;
extern s32 gSpuAddrShift;

/**
 * Writes a 16-bit SPU register value, shifting address-valued registers by the SPU address shift when
 * requested.
 */
void spuSetReverbReg(s32 regIndex, u32 value, s32 isAddress) {
    if (isAddress == 0) {
        *(volatile u16 *)((regIndex * 2) + gSpuRegisterBase) = value;
    } else {
        *(volatile u16 *)((regIndex * 2) + gSpuRegisterBase) = value >> gSpuAddrShift;
    }
}
