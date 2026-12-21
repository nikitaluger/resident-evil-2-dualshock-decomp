/* identical to func_80078FF4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *gSpuRegisters;
extern s32 D_800AB1FC;
extern s32 g_spuAddrShift;
extern u32 D_800AB204;
extern s32 D_800AB208;
/**
 * Encodes/aligs a SPU address and either returns it, returns the shifted register value (-1), or
 * writes the encoded address to a SPU register.
 */
u32 spuEncodeAddress(s32 regIndex, u32 addr) {
    u32 alignedAddr;
    u32 encodedAddr;
    alignedAddr = addr;
    if ((D_800AB1FC != 0) && ((alignedAddr % D_800AB204) != 0)) {
        alignedAddr += D_800AB204;
        alignedAddr &= ~D_800AB208;
    }
    encodedAddr = alignedAddr >> g_spuAddrShift;
    if (regIndex != -2) {
        if (regIndex == -1) {
            return encodedAddr & 0xFFFF;
        }
        goto repair_exit;
    }
    return alignedAddr;
repair_exit:
    *(u16 *)((regIndex * 2) + (u32)gSpuRegisters) = encodedAddr;
    return alignedAddr;
}
