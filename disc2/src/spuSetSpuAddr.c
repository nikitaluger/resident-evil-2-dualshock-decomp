/* identical to func_80085B8C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s16 spuEncodeAddress(s32 arg0, s32 arg1);
extern s16 g_spuMemAddr;
extern s32 g_spuAddrShift;

s32 spuSetSpuAddr(s32 arg0) {
    s16 temp_v0;

    if ((u32)(arg0 - 0x1010) > 0x7EFE8U) {
        return 0;
    }
    temp_v0 = spuEncodeAddress(-1, arg0);
    g_spuMemAddr = temp_v0;
    return (temp_v0 & 0xFFFF) << g_spuAddrShift;
}
