/* identical to spuEncodeAddress in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSpuRegisters;
extern s32 g_spuAddrShift;

void spuSetReverbReg(s32 arg0, u32 arg1, s32 arg2) {
    if (arg2 == 0) {
        *(volatile u16 *)((arg0 * 2) + gSpuRegisters) = arg1;
    } else {
        *(volatile u16 *)((arg0 * 2) + gSpuRegisters) = arg1 >> g_spuAddrShift;
    }
}
