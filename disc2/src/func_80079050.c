/* identical to func_80079098 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSpuRegisters;
extern s32 g_spuAddrShift;
s32 func_80079050(s32 arg0, s32 arg1) {
    u16 temp;
    temp = *(u16 *)((arg0 * 2) + gSpuRegisters);
    if (arg1 == -1) {
        return temp;
    }
    return temp << g_spuAddrShift;
}
